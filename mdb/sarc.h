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
 * Copyright 2018, Joyent Inc.
 */

#ifndef _SARC_H
#define	_SARC_H

#ifdef __cplusplus
extern "C" {
#endif

#define	SARC_WALK_NAME	"sarc"
#define	SARC_WALK_DESC	"walk a sarc cache"

#define	SARC_WALK_HASH_NAME	"sarc_hash"
#define	SARC_WALK_HASH_DESC	"walk a sarc cache using the hash buckets"

struct mdb_walk_state;

extern int sarc_walk_init_arc(struct mdb_walk_state *);
extern int sarc_walk_init_hash(struct mdb_walk_state *);
extern int sarc_walk_step(struct mdb_walk_state *);
extern void sarc_walk_fini(struct mdb_walk_state *);

#ifdef __cplusplus
}
#endif

#endif /* _SARC_H */
