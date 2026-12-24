#ifndef VMAR_LSS_MLNG_COORDINATION_H
#define VMAR_LSS_MLNG_COORDINATION_H
#include "vmar_lss_multilingue/multilingue.h"
#include "vmar_lss_expansion/relevancia.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Language-neutral H17 assessment of a mapped relation. Features and H15/H16
   scope/conflict evidence must be supplied explicitly by the caller. An
   unmapped signature forces abstention. No dictionary or model is modified. */
lss_rel_status lss_mlng_assess(const lss_mlng_signature *,const char *id,
 const char *document,const double features[LSS_REL_DIM],int scope_ok,
 int conflict,lss_rel_result *);
#ifdef __cplusplus
}
#endif
#endif
