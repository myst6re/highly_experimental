/////////////////////////////////////////////////////////////////////////////
//
// spucore_pcm_voice - PCM sample of a voice (internal to spucore)
//
/////////////////////////////////////////////////////////////////////////////

#ifndef __PSX_SPUCORE_PCM_VOICE_H__
#define __PSX_SPUCORE_PCM_VOICE_H__

#include "highly_experimental/spucore_pcm.h"

struct SPUCORE_PCM_VOICE {
  const struct SPUCORE_PCM_SAMPLE *sample; /* NULL: ADPCM */
  uint32 pos;
};

/* NULL when the bank has no sample at address */
const struct SPUCORE_PCM_SAMPLE *EMU_CALL spucore_pcm_find(const struct SPUCORE_PCM_BANK *bank, uint32 address);

/* Next 28 samples (dest NULL: skipped), returns 1 when they are the last ones */
int EMU_CALL spucore_pcm_decode(struct SPUCORE_PCM_VOICE *voice, sint32 *dest);

/* Phase increment scaled by the rate, kept under a block (resampler limit) */
uint32 EMU_CALL spucore_pcm_phase_inc(const struct SPUCORE_PCM_VOICE *voice, uint32 phase_inc);

#endif
