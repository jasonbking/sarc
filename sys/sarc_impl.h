/*
 * This file and its contents are supplied under the terms of the
 * Common Development and Distribution License ("CDDL"), version 1.0.
 * You may only use this file in accordance with the terms of version
 * 1.0 of the CDDL.
 *
 * A full copy of the text of the CDDL should have accompanied this
 * source.  A copy of the CDDL is also available via the Internet at
 * http://www.illumos.org/license/CDDL.
 */

/*
 * Copyright 2018, Joyent, Inc.
 * Copyright 2026 RackTop Systems, Inc.
 */

#ifndef _SARC_IMPL_H
#define	_SARC_IMPL_H

#include <sys/debug.h>
#include <sys/sarc.h>

#ifdef __cplusplus
extern "C" {
#endif

#define	SARC_NUM_LISTS	4	/* MRU, MFU, ghost MRU, ghost MFU */
#define	SARC_LIST_MASK	0x3
#define	SARC_MIN_C	10	/* Largely arbitrary minimum size */

typedef struct sarc_list {
	list_t	sal_list;
	size_t	sal_len;	/* # of entries in list */
} sarc_list_t;

struct sarc {
	sarc_ops_t	sarc_ops;		/* RO */
	size_t		sarc_link_off;		/* RO */
	size_t		sarc_tag_off;		/* RO */
	size_t		sarc_nbuckets;		/* RO */
	size_t		sarc_c;
	size_t		sarc_p;
	size_t		sarc_elsize;
	sarc_list_t	sarc_list[SARC_NUM_LISTS];	/* MRU, MFU, etc */
	sarc_list_t	sarc_bucket[];			/* hash buckets */
};

#define	SARC_LIST(_sarc, _lnk) \
	(&(_sarc)->sarc_list[(_lnk)->sal_flags & SARC_LIST_MASK])

static inline sarc_link_t *
obj_to_link(struct sarc *s, void *o)
{
	char *p = o;

	return ((sarc_link_t *)p + s->sarc_link_off);
}

static inline void *
link_to_obj(struct sarc *s, sarc_link_t *l)
{
	char *p = (char *)l;

	return (p - s->sarc_link_off);
}

static inline void *
obj_to_tag(struct sarc *s, void *o)
{
	char *p = o;

	return (p + s->sarc_tag_off);
}

#ifdef __cplusplus
}
#endif

#endif /* _SARC_IMPL_H */
