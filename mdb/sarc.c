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
 */

#include <mdb/mdb_modapi.h>
#include <mdb/mdb_ctf.h>

#include <sys/types.h>
#include <sys/sarc.h>
#include <sys/sarc_impl.h>

typedef struct sarc_walk_data {
	size_t	swd_link_off;
} sarc_walk_data_t;

typedef struct mdb_sarc {
	size_t sarc_link_off;
	size_t sarc_nbuckets;
} mdb_sarc_t;

static int
sarc_walk_init(mdb_walk_state_t *wsp, boolean_t use_arc)
{
	mdb_sarc_t sarc = { 0 };
	sarc_walk_data_t *swd;
	uintptr_t base;
	size_t i, n;
	ssize_t sarc_list_size;
	int arc_off, bucket_off, list_off;

	/*  mdb_ctf_offsetof_by_name() will print any errors */
	arc_off = mdb_ctf_offsetof_by_name("sarc_t", "sarc_list");
	if (arc_off == -1)
		return (WALK_ERR);

	bucket_off = mdb_ctf_offsetof_by_name("sarc_t", "sarc_bucket");
	if (bucket_off == -1)
		return (WALK_ERR);

	list_off = mdb_ctf_offsetof_by_name("sarc_list_t", "sal_list");
	if (list_off == -1)
		return (WALK_ERR);

	sarc_list_size = mdb_ctf_sizeof_by_name("sarc_list_t");
	if (sarc_list_size == -1)
		return (WALK_ERR);

	if (mdb_ctf_vread(&sarc, "sarc_t", "mdb_sarc_t", wsp->walk_addr,
	    0) == -1) {
		mdb_warn("failed to read sarc_t at %#lx", wsp->walk_addr);
		return (WALK_ERR);
	}

	wsp->walk_data = swd = mdb_zalloc(sizeof (*swd), UM_SLEEP);

	swd->swd_link_off = sarc.sarc_link_off;

	if (use_arc) {
		base = wsp->walk_addr + arc_off;
		n = SARC_NUM_LISTS;
	} else {
		base = wsp->walk_addr + bucket_off;
		n = sarc.sarc_nbuckets;
	}

	for (i = 0; i < n; i++) {
		wsp->walk_addr = base + i * sarc_list_size + list_off;

		if (mdb_layered_walk("list", wsp) == -1) {
			mdb_warn("can't walk sarc_t");
			mdb_free(swd, sizeof (*swd));
			return (WALK_ERR);
		}
	}

	return (WALK_NEXT);
}

int
sarc_walk_init_arc(mdb_walk_state_t *wsp)
{
	return (sarc_walk_init(wsp, B_TRUE));
}

int
sarc_walk_init_hash(mdb_walk_state_t *wsp)
{
	return (sarc_walk_init(wsp, B_FALSE));
}

int
sarc_walk_step(mdb_walk_state_t *wsp)
{
	sarc_walk_data_t *swd = wsp->walk_data;
	uintptr_t addr = wsp->walk_addr - swd->swd_link_off;

	return (wsp->walk_callback(addr, wsp->walk_layer, wsp->walk_cbdata));
}

void
sarc_walk_fini(mdb_walk_state_t *wsp)
{
	sarc_walk_data_t *swd = wsp->walk_data;

	mdb_free(swd, sizeof (*swd));
}
