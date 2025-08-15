/* Author: Han Oh (han.oh@samsung.com) */
#ifndef _DIAACENCODER_H_
#define _DIAACENCODER_H_

#ifdef __cplusplus
extern "C"
{
#endif
/*************************************************************************/
/*          System LSI Home Platform Team Typdef Standard                */
/*************************************************************************/
/*     Types               Type Define    Prefix Examples       Bytes    */
/*-----------------------  -----------    ------ --------------  ---     */
typedef char                   Int8   ;/*    b   Int8    bName    1      */
typedef char                *  pInt8  ;/*   pb   pInt8   pbNmae   1      */
typedef unsigned char          Uint8  ;/*   ub   Uint8   ubCount  1      */
typedef unsigned char       *  pUint8 ;/*  pub   pUint8  pubCount 1      */
typedef short int              Int16  ;/*    s   Int16   sCount   2      */
typedef short int           *  pInt16 ;/*   ps   pInt16  psCount  2      */
typedef unsigned short int     Uint16 ;/*   us   Uint16  usCount  2      */  
typedef unsigned short int  *  pUint16;/*  pus  pUint16 pusCount  2      */  
typedef int                    Int32  ;/*    i   Int32   iCount   4      */
typedef int                 *  pInt32 ;/*   pi   pInt32  piCount  4      */

#ifndef _DIAACDECODER_H_
typedef unsigned long int      Uint32 ;/*   ui   Uint32  uiCount  4      */
typedef unsigned long int   *  pUint32;/*  pui   pUnit32 puiCount 4      */
#endif

typedef float                  Float  ;/*    f   Float   fCount   4      */
typedef float               *  pFloat ;/*   pf   pFloat  pfCount  4      */
typedef double                 Uint64 ;/*    d   Uint64  dCount   8      */
typedef double              *  pUint64;/*   pd   pUint64 pdCount  8      */
typedef char                   Bool   ;/* cond   Bool    condTrue 8 T/F  */
typedef void                   Void   ;/*    v   Void    vFlag    4      */
typedef void                *  pVoid  ;/*   pv   pVoid   pvFlag   4      */
typedef int Word32;
typedef short Word16;
typedef unsigned char UWord8;

#define EXPORT      extern
#define STATIC      static
#define ERRORCODE   Uint32 

#define MAX_CHANNEL          (2)
#define FRAME_LENGTH      (1024)
#define WAV_HEADER_LENGTH   (44)

#define SCRATCH_MEM_SIZE    (12 * FRAME_LENGTH)
#define INP_BUF_IDX         (0)
#define OUT_BUF_IDX         (1)

#define ADTS_HDR	0
#define GA_HDR	1
#define MPEG4	4
#define MPEG2	2
#define MPEG_VERSION	MPEG4
#define OUT_BUF_SIZE	768 // 768 * sizeof(Int8)

#define SIP_AUDIO_AAC_ENCODER_LO_PRIORITY_MEM     0
#define SIP_AUDIO_AAC_ENCODER_HI_PRIORITY_MEM     1
#define SIP_AUDIO_AAC_ENCODER_PERSIST_MEM         2
#define SIP_AUDIO_AAC_ENCODER_SCRATCH_MEM         3


// Commands define for *Config() ApI function
#define SIP_AUDIO_AAC_ENCODER_INPBUF_ADDR              0
#define SIP_AUDIO_AAC_ENCODER_OUTBUF_ADDR              1
#define SIP_AUDIO_AAC_ENCODER_PERSIST_MEM_INFO         2
#define SIP_AUDIO_AAC_ENCODER_PERSIST_MEM_PTR          3
#define SIP_AUDIO_AAC_ENCODER_SCRATCH_MEM_INFO         4
#define SIP_AUDIO_AAC_ENCODER_SCRATCH_MEM_PTR          5
#define SIP_AUDIO_AAC_ENCODER_INIT                     6
#define SIP_AUDIO_AAC_ENCODER_INPUT_SAMPLES			   7

#define SIP_AUDIO_AAC_ENCODER_CONFIG_BIT_RATE		   8
#define SIP_AUDIO_AAC_ENCODER_CONFIG_MPEG_VERSION	   9
#define SIP_AUDIO_AAC_ENCODER_CONFIG_HEADER_TYPE      10
#define SIP_AUDIO_AAC_ENCODER_CONFIG_NUM_CHANNELS     11
#define SIP_AUDIO_AAC_ENCODER_CONFIG_SAMP_FREQUENCY   12
#define SIP_AUDIO_AAC_ENCODER_CONFIG_TNS              13

// Error Codes for invalid inputs for Set API
#define SIP_AUDIO_AAC_ENCODER_INVALID_INDEX_ERROR		100
#define SIP_AUDIO_AAC_ENCODER_INVALID_ADDR_ERROR		101
#define SIP_AUDIO_AAC_ENCODER_INVALID_MEM_ALLOC_ERROR	102
#define SIP_AUDIO_AAC_ENCODER_INVALID_MPEG_VERSION		103
#define SIP_AUDIO_AAC_ENCODER_INVALID_HEADER_TYPE		104
#define SIP_AUDIO_AAC_ENCODER_INVALID_NUM_OF_CHANNELS	105
#define SIP_AUDIO_AAC_ENCODER_INVALID_SAMP_FREQ			106
#define SIP_AUDIO_AAC_ENCODER_INVALID_FLAG				107
#define SIP_AUDIO_AAC_ENCODER_INVALID_BIT_RATE			108
#define SIP_AUDIO_AAC_ENCODER_INVALID_COMMAND_ERROR		109
#define SIP_AUDIO_AAC_ENCODER_INVALID_NUM_INPUT_SAMPLES 110

typedef struct GAAC_PARM_Struct
{
	int    Ch_Transform;
	int    GIST_NR;
	int     GIST_NR_zoomFlag;
	int    BANDWIDTH;
	int    SAMPLING_RATE;
	int    BITRATE;
	int    CHAN_INFO;
	int   bitrateset;
} GAAC_PARM;


// Memory Table Descriptor
typedef struct SsbSipAudioAacEncoderMemInfoStruct
{
	Int32 iSize;       // size of the memory in bytes
	Int32 iAlignment;  // alignment in bytes
	Int32 iPriority;   // high or low priority

} SsbSipAudioAacEncoderMemInfo_t;

// AAC Encoder Configuration
typedef struct SsbSipAudioAacEncoderConfigStruct 
{
	Int16 iMpegVersion ;    // MPEG2(2) or MPEG4(4)

	Int16 sHeaderType;      // 0 -> ADTS / 1-> GA

	Int32 iFsamp;           // sampling frequency info  

	Int16 sCh;		        // number of channels

	Int32 iBitRate;         // Bitrate per channel

	Int32 iCutOff;			// Cut-off flag for LPF - Not Supported

	Int16 sUseTns;          // Temporal noise shaping

	Int16 sUseIs;           // Intensity Stereo - Not Supported

	Int16 sUsePns;			// MPEG 4 tools
	// Perceptual Noise Substitution - Not Supported

	Int16 sUseMs;			// Mid Side Stereo - Not Supported

} SsbSipAudioAacEncoderConfig_t;  

// AAC Encoder Frame Information
typedef struct SsbSipAudioAacEncoderFrameInfoStruct
{

	Int32 iNumSamples;		// Number of samples to be coded
	Int32 iNumCodedSamples;	// Number of samples coded

} SsbSipAudioAacEncoderFrameInfo_t;



typedef struct SsbSipAudioAacEncoderStruct
{
	// Internal Project Property
	// Pointer to respective state structure
	void *pSsbAudioAacEncoder;

	void *pvAudioAacEncoderPersist;
	void *pvAudioAacEncoderScratch;

	SsbSipAudioAacEncoderMemInfo_t   strtMemInfoPersist;
	SsbSipAudioAacEncoderMemInfo_t   strtMemInfoScratch;
	SsbSipAudioAacEncoderConfig_t    strtAacEncoderConfig;
	SsbSipAudioAacEncoderFrameInfo_t strtAacEncoderFrameInfo;

	// Array index for input/output buffers
	Int32 iInpIdx;
	Int32 iOutIdx;

	// Virtual IO Pad Connecting (i.e., Virtual wiring for Virtual IP)
	// Input/Output Buffer Pointers
	Int32 *piAudioAacEncoderBuffer[2];

} SsbSipAudioAacEncoder_t;


SsbSipAudioAacEncoder_t *AACPlus_Enc_memory_INIT(Uint32 memptr);
//int SsbSipAudioInOutBufferConfig(pInt16 psInBuf, pInt16 psOutBuf, Int16 iNumSamples);
int SsbSipAudioInOutBufferConfig(void *handle, pInt16 psInBuf, pInt16 psOutBuf, Int16 iNumSamples);
//int SsbSipAudioAacEncoderConfig(SsbSipAudioAacEncoder_t *handle, Int32 bitrate, Int32 sf, Int16 nch,  Int32 header);
int SsbSipAudioAacEncoderConfig(void *handle, Int32 header, GAAC_PARM * PARMofGAAC);

	// API for AAC Encoder Set Config
ERRORCODE SsbSipAudioAacEncoderSetConfig(
		SsbSipAudioAacEncoder_t *handle,
		Int32 iCmd,
		void *pvValue,
		Int32 iIdx);


	// API for AAC Encoder Get Config
void *SsbSipAudioAacEncoderGetConfig(
		SsbSipAudioAacEncoder_t *handle,
		Int32 iCmd,
		Int32 iIdx);


	// API for AAC Encoder Execute
Int32 SsbSipAudioAacEncoderExe(SsbSipAudioAacEncoder_t *handle, GAAC_PARM *PARMofGAAC);

Word32 AACEncoderGetMem(Word32 numChannels, Word32 object_type);

Word32 AACEncoderInit (
					   void     *ptr,                   /* i/o:  - : configuration structure       */
					   void     *config,                /* in :  - : configuration structure       */                  
					   void     *scratch1,
					   int cutofFreq);



Word32 AACEncode(
		void   * ptr,                   /* i/o:  - : state structure                */
		Word16 *inBuf ,                 /* in : Q0 : time domain i/p samples        */
		Word16 numSamples ,             /* in :  - : number of i/p samples          */
		UWord8 * outBuf,
		GAAC_PARM *PARAMofGAAC);               /* out:  - : AAC coded bitstream            */


int GIST_NR_Init();

#ifdef __cplusplus
	}
#endif

#endif
