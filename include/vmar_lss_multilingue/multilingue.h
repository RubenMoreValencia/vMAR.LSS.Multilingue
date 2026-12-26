#ifndef VMAR_LSS_MULTILINGUE_H
#define VMAR_LSS_MULTILINGUE_H
#include "vmar_lss/infra.h"
#include "vmar_lss/context.h"
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define LSS_MLNG_VERSION "0.2.1-h22-candidate"
#define LSS_MLNG_NONE SIZE_MAX
typedef enum { LSS_MLNG_OK=0,LSS_MLNG_ARGUMENT=1,LSS_MLNG_UTF8=2,LSS_MLNG_MEMORY=3,LSS_MLNG_CONTRACT=4 } lss_mlng_status;
typedef enum { LSS_MLNG_OTHER,LSS_MLNG_NOUN,LSS_MLNG_PRONOUN,LSS_MLNG_VERB,LSS_MLNG_AUX,LSS_MLNG_PARTICLE } lss_mlng_pos;
enum { LSS_MLNG_NEG=1,LSS_MLNG_MODAL=2,LSS_MLNG_BOUNDARY=4 };
typedef enum {LSS_MLNG_SVO,LSS_MLNG_SOV,LSS_MLNG_VSO} lss_mlng_order;
/* Forms and cues use the same normalized spelling as the selected profile. */
typedef struct {
 const char *form,*lemma,*features,*concept,*relation;
 lss_mlng_pos pos;unsigned flags;
} lss_mlng_entry;
typedef struct {const char *phrase,*intent;unsigned priority;} lss_mlng_cue;
typedef struct {
 vmar_lss_language_profile contract;
 const lss_mlng_entry *entries;size_t entry_count;
 const lss_mlng_cue *cues;size_t cue_count;
 lss_mlng_order order;size_t window;
 int fold_spanish_accents; /* 0 preserves accents; 1 folds áéíóúü, preserves ñ */
} lss_mlng_profile;
typedef struct {
 vmar_lss_span span;const char *normalized;size_t alternatives,entry_index,clause;
} lss_mlng_token;
typedef struct {
 size_t predicate;int missing_subject,missing_object,ambiguous;
} lss_mlng_unresolved;
typedef struct {
 size_t tokens,recognized,unknown,ambiguous,relations,unresolved;
} lss_mlng_metrics;
typedef struct lss_mlng_result lss_mlng_result;
/* Profile is borrowed for the call only. Result owns its document and token views.
   Ambiguous entries are exposed and never silently resolved. */
/* Contextual alternatives from a validated profile. IDs and evidence are
   provided in caller-owned ids[capacity][32] (entry index scoped to profile revision). A caller
   may add independently annotated features before lss_ctx_resolve.
   Query with out=NULL, capacity=0; insufficient capacity returns CONTRACT. */
lss_mlng_status lss_mlng_context_candidates(const lss_mlng_profile *,const char *token,
 lss_ctx_candidate *out,char (*ids)[32],size_t capacity,size_t *needed);
lss_mlng_status lss_mlng_validate_profile(const lss_mlng_profile *);
lss_mlng_status lss_mlng_analyze(const lss_mlng_profile *,const char *document_id,
 const char *source,const char *question,lss_mlng_result **);
void lss_mlng_free(lss_mlng_result *);
const vmar_lss_document *lss_mlng_document(const lss_mlng_result *);
size_t lss_mlng_token_count(const lss_mlng_result *);
const lss_mlng_token *lss_mlng_token_at(const lss_mlng_result *,size_t);
/* Alternative indices refer to the supplied profile entries. */
size_t lss_mlng_alternative(const lss_mlng_result *,size_t token,size_t alternative);
size_t lss_mlng_unresolved_count(const lss_mlng_result *);
const lss_mlng_unresolved *lss_mlng_unresolved_at(const lss_mlng_result *,size_t);
lss_mlng_metrics lss_mlng_get_metrics(const lss_mlng_result *);
const char *lss_mlng_intent(const lss_mlng_result *);
/* Curated Spanish pilot, immutable for process lifetime. */
const lss_mlng_profile *lss_es_profile(void);
/* Concepts are explicitly curated identifiers, empty when unknown. The
   signature strings are borrowed from the result until it is freed. */
typedef struct {
 const char *subject,*relation,*object,*polarity,*modality,*producer;
 vmar_lss_span evidence;
 int resolved;
} lss_mlng_signature;
typedef struct {
 size_t matched,left_only,right_only,unresolved_left,unresolved_right;
} lss_mlng_alignment;
size_t lss_mlng_signature_count(const lss_mlng_result *);
lss_mlng_status lss_mlng_signature_at(const lss_mlng_result *,size_t,lss_mlng_signature *);
/* Exact multiset comparison of explicitly mapped signatures. Unknown
   signatures are counted separately. Caller establishes document pairing. */
lss_mlng_status lss_mlng_align(const lss_mlng_signature *,size_t,
 const lss_mlng_signature *,size_t,lss_mlng_alignment *);
lss_mlng_status lss_mlng_compare(const lss_mlng_result *,const lss_mlng_result *,lss_mlng_alignment *);
#ifdef __cplusplus
}
#endif
#endif
