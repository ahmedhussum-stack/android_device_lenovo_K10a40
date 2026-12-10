/*
 *  compress_params.h - ALSA compressed stream parameters definitions
 */

#ifndef __SOUND_COMPRESS_PARAMS_H
#define __SOUND_COMPRESS_PARAMS_H

#include <linux/types.h>

/* Audio codec profiles */
#define SND_AUDIOPROFILE_UNUSED             0x0

/* AAC profiles */
#define SND_AUDIOPROFILE_AAC                0x1
#define SND_AUDIOPROFILE_AAC_LC             0x1
#define SND_AUDIOPROFILE_AAC_MAIN           0x2
#define SND_AUDIOPROFILE_AAC_SSR            0x3
#define SND_AUDIOPROFILE_AAC_LTP            0x4
#define SND_AUDIOPROFILE_AAC_HE_V1          0x5
#define SND_AUDIOPROFILE_AAC_SCALABLE       0x6
#define SND_AUDIOPROFILE_AAC_ERLC           0x7
#define SND_AUDIOPROFILE_AAC_LD             0x8
#define SND_AUDIOPROFILE_AAC_HE_V2          0x9
#define SND_AUDIOPROFILE_AAC_ELD            0xa

/* Audio codec modes */
#define SND_AUDIOMODE_UNUSED                0x0

/* AAC modes */
#define SND_AUDIOMODE_AAC_MAIN              0x1
#define SND_AUDIOMODE_AAC_LC                0x2
#define SND_AUDIOMODE_AAC_SSR               0x3
#define SND_AUDIOMODE_AAC_LTP               0x4
#define SND_AUDIOMODE_AAC_HE                0x5
#define SND_AUDIOMODE_AAC_SCALABLE          0x6
#define SND_AUDIOMODE_AAC_ERLC              0x7
#define SND_AUDIOMODE_AAC_LD                0x8
#define SND_AUDIOMODE_AAC_HE_PS             0x9
#define SND_AUDIOMODE_AAC_HE_MPS            0xa

/* WMA formats */
#define SND_AUDIOSTREAMFORMAT_UNUSED        0x0
#define SND_AUDIOSTREAMFORMAT_WMA4416       0x1
#define SND_AUDIOSTREAMFORMAT_WMA4816       0x2
#define SND_AUDIOSTREAMFORMAT_WMA4824       0x3
#define SND_AUDIOSTREAMFORMAT_WMA9624       0x4

/* Audio codecs */
#define SND_AUDIOCODEC_PCM                  0x00000001
#define SND_AUDIOCODEC_MP3                  0x00000002
#define SND_AUDIOCODEC_AMR                  0x00000003
#define SND_AUDIOCODEC_AMRWB                0x00000004
#define SND_AUDIOCODEC_AMRWBPLUS            0x00000005
#define SND_AUDIOCODEC_AAC                  0x00000006
#define SND_AUDIOCODEC_WMA                  0x00000007
#define SND_AUDIOCODEC_REAL                 0x00000008
#define SND_AUDIOCODEC_VORBIS               0x00000009
#define SND_AUDIOCODEC_FLAC                 0x0000000A
#define SND_AUDIOCODEC_IEC61937             0x0000000B
#define SND_AUDIOCODEC_G723_1               0x0000000C
#define SND_AUDIOCODEC_G729                 0x0000000D
#define SND_AUDIOCODEC_BESTONE              0x0000000E
#define SND_AUDIOCODEC_ALAC                 0x0000000F
#define SND_AUDIOCODEC_APE                  0x00000010
#define SND_AUDIOCODEC_AAC_ADTS             0x00000011
#define SND_AUDIOCODEC_AAC_LATM             0x00000012
#define SND_AUDIOCODEC_TRUEHD               0x00000013
#define SND_AUDIOCODEC_DTS                  0x00000014

/* Codec channel / format configurations */
struct snd_enc_wma {
    __u32 chan_cfg;
    __u32 bit_rate;
    __u16 encoder_tag;
    __u16 bits_per_sample;
    __u32 ch_mask;
    __u32 encode_opt;
    __u32 adv_encode_opt;
    __u32 adv_encode_opt2;
    __u32 reserved[8];
};

struct snd_enc_vorbis {
    __u32 quality;
    __u32 bitrate_min;
    __u32 bitrate_max;
    __u32 reserved[4];
};

struct snd_enc_real {
    __u32 quant_bits;
    __u32 start_region;
    __u32 num_regions;
    __u32 reserved[4];
};

struct snd_enc_flac {
    __u32 num_blocks;
    __u32 sample_rate;
    __u32 ch_mode;
    __u32 bits_per_sample;
    __u32 reserved[4];
};

struct snd_enc_generic {
    __u32 bw;
    __u32 reserved[4];
};

union snd_codec_options {
    struct snd_enc_wma wma;
    struct snd_enc_vorbis vorbis;
    struct snd_enc_real real;
    struct snd_enc_flac flac;
    struct snd_enc_generic generic;
};

struct snd_codec_desc {
    __u32 max_ch;
    __u32 sample_rates[15];
    __u32 num_sample_rates;
    __u32 bit_rate[15];
    __u32 num_bitrates;
    __u32 rate_control;
    __u32 profiles;
    __u32 modes;
    __u32 formats;
    __u32 min_buffer;
    __u32 max_buffer;
    __u32 reserved[8];
};

struct snd_codec {
    __u32 id;
    __u32 ch_in;
    __u32 ch_out;
    __u32 sample_rate;
    __u32 bit_rate;
    __u32 rate_control;
    __u32 profile;
    __u32 level;
    __u32 ch_mode;
    __u32 format;
    __u32 align;
    __u32 options[4];
    __u32 reserved[3];
    union snd_codec_options enc_options;
};

#endif /* __SOUND_COMPRESS_PARAMS_H */
