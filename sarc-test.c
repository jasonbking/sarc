#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include <sys/debug.h>
#include <sys/sarc.h>
#include <inttypes.h>
#include <err.h>
#include <unistd.h>

typedef struct test {
	uint64_t	t_val;
	sarc_link_t	t_link;
} test_t;

static uint64_t
test_hash(const void *p)
{
	const uint64_t *valp = p;
	return (*valp);
}

static int
test_cmp(const void *a, const void *b)
{
	const uint64_t *l = a;
	const uint64_t *r = b;
	return ((*l == *r) ? 0 : 1);
}

static void
test_dtor(void *arg)
{
	free(arg);
}

sarc_t *mysarc;

static sarc_ops_t mysarc_ops = {
	.sao_hash = test_hash,
	.sao_cmp = test_cmp,
	.sao_dtor = test_dtor,
	.sao_fetch = sarc_nofetch,
	.sao_evict = sarc_noevict
};

int
main(int argc, char **argv)
{
	uint64_t *vals = NULL;
	test_t *t = NULL;
	int i, n;

	if (argc < 2) {
		fprintf(stderr, "Usage: %s num_of_entries\n", argv[0]);
		exit(1);
	}

	VERIFY0(sarc_create(&mysarc, n, 31, &mysarc_ops, sizeof (test_t),
	    offsetof(test_t, t_link), offsetof(test_t, t_val), 0));

	n = atoi(argv[1]);

	if ((vals = calloc(n, sizeof (uint64_t))) == NULL)
		err(EXIT_FAILURE, "calloc failed");

	for (i = 0; i < n; i++) {
		if ((t = calloc(1, sizeof (test_t))) == NULL)
			err(EXIT_FAILURE, "calloc failed");

		arc4random_buf(&t->t_val, sizeof (uint64_t));
		vals[i] = t->t_val;
		sarc_insert(mysarc, t);
		printf("Added entry 0x%p\n", t);
	}

	/* Move some entries from MRF to MFU */
	for (i = 0; i < n / 3; i++)
		VERIFY3P(sarc_lookup(mysarc, vals + i), !=, NULL);

	printf("pid %u\nsarc: 0x%p\nAdded %d entries, waiting...\n",
	    (unsigned int)getpid(), mysarc, n);

	pause();
	return (0);
}
