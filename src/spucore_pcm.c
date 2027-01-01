/////////////////////////////////////////////////////////////////////////////
//
// spucore_pcm - 16-bit PCM samples played in place of SPU ADPCM samples
//
/////////////////////////////////////////////////////////////////////////////

#ifndef EMU_COMPILE
#error "Hi I forgot to set EMU_COMPILE"
#endif

#include "spucore_pcm_voice.h"

const struct SPUCORE_PCM_SAMPLE *EMU_CALL spucore_pcm_find(const struct SPUCORE_PCM_BANK *bank, uint32 address)
{
  uint32 lo = 0;
  uint32 hi = bank->count;
  while (lo < hi) {
    uint32 mid = lo + (hi - lo) / 2;
    if (bank->samples[mid].address < address) {
      lo = mid + 1;
    } else {
      hi = mid;
    }
  }
  if (lo < bank->count && bank->samples[lo].address == address && bank->samples[lo].length != 0) {
    return bank->samples + lo;
  }
  return NULL;
}

int EMU_CALL spucore_pcm_decode(struct SPUCORE_PCM_VOICE *voice, sint32 *dest)
{
  const struct SPUCORE_PCM_SAMPLE *s = voice->sample;
  int loops = s->loops != 0 && s->loop_start < s->length;
  uint32 pos = voice->pos;
  int i;
  for (i = 0; i < 28; i++) {
    if (pos >= s->length) {
      if (!loops) {
        break;
      }
      pos = s->loop_start;
    }
    if (dest != NULL) {
      dest[i] = s->data[pos];
    }
    pos++;
  }
  if (dest != NULL) {
    for (; i < 28; i++) {
      dest[i] = 0;
    }
  }
  voice->pos = pos;
  /* Like the ADPCM end flag: the last block is played, then the voice ends */
  return !loops && pos >= s->length;
}

uint32 EMU_CALL spucore_pcm_phase_inc(const struct SPUCORE_PCM_VOICE *voice, uint32 phase_inc)
{
  uint32 rate = voice->sample->rate != 0 ? voice->sample->rate : 0x10000;
  uint32 inc = (uint32)(((uint64)phase_inc * rate) >> 16);
  if (inc > 0x18000) {
    inc = 0x18000;
  }
  return inc;
}
