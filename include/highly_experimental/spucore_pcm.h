/////////////////////////////////////////////////////////////////////////////
//
// spucore_pcm - 16-bit PCM samples played in place of SPU ADPCM samples
//
/////////////////////////////////////////////////////////////////////////////

#ifndef __PSX_SPUCORE_PCM_H__
#define __PSX_SPUCORE_PCM_H__

#include "emuconfig.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
** A voice keyed on at address plays data instead of the ADPCM sample there,
** with the same pitch, envelope, volumes and reverb.
** rate scales the pitch in 16.16 (0x10000 or 0: one PCM sample per output
** sample at pitch 0x1000). loop_start is used when loops is not 0.
*/
struct SPUCORE_PCM_SAMPLE {
  uint32 address;
  const sint16 *data;
  uint32 length;
  uint32 loop_start;
  uint32 loops;
  uint32 rate;
};

/* Sorted by address, kept alive by the caller while it is set */
struct SPUCORE_PCM_BANK {
  const struct SPUCORE_PCM_SAMPLE *samples;
  uint32 count;
};

/* NULL: no PCM sample. Reset by spucore_clear_state */
void EMU_CALL spucore_set_pcm_bank(void *state, const struct SPUCORE_PCM_BANK *bank);
void EMU_CALL spu_set_pcm_bank(void *state, const struct SPUCORE_PCM_BANK *bank);

#ifdef __cplusplus
}
#endif

#endif
