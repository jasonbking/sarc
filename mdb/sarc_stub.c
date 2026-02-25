#include <sys/mdb_modapi.h>
#include "sarc.h"
static const mdb_walker_t walkers[] = {
	{ SARC_WALK_NAME, SARC_WALK_DESC,
	    sarc_walk_init_arc, sarc_walk_step, sarc_walk_fini },
	{ SARC_WALK_HASH_NAME, SARC_WALK_HASH_DESC,
	    sarc_walk_init_hash, sarc_walk_step, sarc_walk_fini },
	{ NULL }
};

static const mdb_modinfo_t modinfo = {
	MDB_API_VERSION, NULL, walkers
};

const mdb_modinfo_t *
_mdb_init(void)
{
	return (&modinfo);
}
