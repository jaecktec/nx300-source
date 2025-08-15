#ifndef _DIAACDECODER_H_
#define _DIAACDECODER_H_

#define AACDEC_MEM_SIZE 20860

#ifdef __cplusplus
extern "C"
{
#endif

	/*
	// ---------------------------------------------------------------------------
	// Struct/Union Types and define
	// ---------------------------------------------------------------------------
	*/

	/*************************************************************************/
	/*          System LSI Home Platform Team Typdef Standard                */
	/*************************************************************************/
	/*     Types               Type Define    Prefix Examples       Bytes    */
	/*-----------------------  -----------    ------ --------------  ---     */
	//typedef char                   Int8   ;/*    b   Int8    bName    1      */
	typedef char                *  pInt8  ;/*   pb   pInt8   pbNmae   1      */
	//typedef unsigned char          Uint8  ;/*   ub   Uint8   ubCount  1      */
	typedef unsigned char       *  pUint8 ;/*  pub   pUint8  pubCount 1      */
	//typedef short int              Int16  ;/*    s   Int16   sCount   2      */
	typedef short int           *  pInt16 ;/*   ps   pInt16  psCount  2      */
	//typedef unsigned short int     Uint16 ;/*   us   Uint16  usCount  2      */  
	typedef unsigned short int  *  pUint16;/*  pus  pUint16 pusCount  2      */  
	//typedef int                    Int32  ;/*    i   Int32   iCount   4      */
	typedef int                 *  pInt32 ;/*   pi   pInt32  piCount  4      */
	//typedef unsigned int           Uint32 ;/*   ui   Uint32  uiCount  4      */
	
	//typedef float                  Float  ;/*    f   Float   fCount   4      */
	//typedef float               *  pFloat ;/*   pf   pFloat  pfCount  4      */
	//typedef double                 Uint64 ;/*    d   Uint64  dCount   8      */
	typedef double              *  pUint64;/*   pd   pUint64 pdCount  8      */
	typedef char                   Bool   ;/* cond   Bool    condTrue 8 T/F  */
	//typedef void                   Void   ;/*    v   Void    vFlag    4      */
	typedef void                *  pVoid  ;/*   pv   pVoid   pvFlag   4      */


	typedef int Int32;
	typedef short Int16;
	
	typedef int Word32;
	typedef short Word16;
	typedef char Word8;
	typedef unsigned int UWord32;
	typedef unsigned short UWord16;
	typedef unsigned char UWord8;

	/*************************************************************************/
	/*                   System Specific Standard                            */
	/*************************************************************************/
#define EXPORT      extern
#define STATIC      static
#ifndef _DIAACENCODER_H_
#define ERRORCODE   Int32
typedef unsigned int Uint32;
typedef unsigned int        *  pUint32;/*  pui   pUnit32 puiCount 4      */
#endif

#define FMT_16BIT 1
#define FMT_24BIT 2
#define END_CODING -1
#define FATAL_ERROR -100

#define SCRATCH_MEM_SIZE    (12 * 1024) // Adding 10 KB of Scratch Data for the imaginary QMF buffer	

#define PCM_SAMPLE_BITS_16  (16)
#define PCM_SAMPLE_BITS_24  (24)
#define INP_BUF_IDX         (0)
#define OUT_BUF_IDX         (1)
#define SBR_OUT_BUF_IDX     (2)
	//#define MIN_STREAMSIZE      (768)  // Original SWC Settings

#define MIN_STREAMSIZE      1024//4096//(768 * 4)   // Anshul: Temporary fix 
	//    for Hanging problem
#define MAX_CHANNELS        2
	//#define MAX_SYNTAX_ELEMENTS 48
#define MAX_SYNTAX_ELEMENTS 2
#define MAX_WINDOW_GROUPS    8
#define MAX_SFB             51
#define MAX_LTP_SFB         40
#define MAX_LTP_SFB_S        8


#define SIP_AUDIO_AAC_DECODER_LO_PRIORITY_MEM     0
#define SIP_AUDIO_AAC_DECODER_HI_PRIORITY_MEM     1
#define SIP_AUDIO_AAC_DECODER_PERSIST_MEM         2
#define SIP_AUDIO_AAC_DECODER_SCRATCH_MEM         3

	// Memory Table Descriptor
	typedef struct SsbSipAudioAacDecoderMemInfoStruct
	{
		Int32 iSize;       // size of the memory in bytes
		Int32 iAlignment;  // alignment in bytes
		Int32 iPriority;   // high or low priority

	} SsbSipAudioAacDecoderMemInfo_t;

	// AAC Decoder Configuration
	typedef struct SsbSipAudioAacDecoderConfigStruct
	{
		Int16  defObjectType;  // object type which can be AACLC, ERAACLC, etc
		Uint32 defSampleRate;  // sampling freq of the decoded stream
		Uint32 outputFormat;   // output quant. level (16 or 24 bit)
		Uint32 defNumChannels; // number of channels

	} SsbSipAudioAacDecoderConfig_t;

	// AAC Decoder Frame Information
	typedef struct SsbSipAudioAacDecoderFrameInfoStruct
	{
		Int32 bytesconsumed;
		Int32 error;
		Int32 samples;
		//Int32 FRAME_LENGTH
		//#ifdef _SBR_
		Int32 sbrsamples;
		Int32 sbr_present_flag; //HWCHO
		//#endif
	} SsbSipAudioAacDecoderFrameInfo_t;

	typedef struct
	{
		Word16 syncword;     
		Word8 id;			
		Word8 layer;		
		Word8 protection_absent;	 
		Word8 profile;
		Word8 sf_index;				
		Word8 private_bit;          
		Word8 channel_configuration;
		Word8 original;
		Word8 home;					
		Word32 emphasis;            
		Word8 copyright_identification_bit;			 
		Word8 copyright_identification_start;		
		Word16 aac_frame_length;             		
		Word16 adts_buffer_fullness;				
		Word8 no_raw_data_blocks_in_frame;        	
		Word32 crc_check;							
	} adts_header, *adts_header_ptr;

	typedef struct
	{
		Word16	defObjectType;			/* object type which can be AACLC, ERAACLC, etc						*/
		UWord32 defSampleRate;			/* sampling frequency of the decoded stream							*/
		UWord32 outputFormat;			/* output quantization level : either 16 bit or 24 bit				*/
		UWord32 defNumChannels;			/* number of channels of the decoded stream							*/
	} AACDecodeConfig, *AACDecodeConfigPtr;

	typedef struct
	{
		Word32 bytesconsumed;			/* the number of bytes consumed by the decoder in a frame			*/
		Word32 error;					/* error code in case of error. It is 0 if no error occured			*/
		Word32 samples;					/* number of samples the decoder output in a frame: can be			*/
		//#ifdef _SBR_
		Word32 sbrsamples;

		//##################################
		// YREOM YE-02
		Word32 sbr_present_flag;
		//##################################


		//#endif
	} AACDecFrameInfo;	

	typedef AACDecodeConfig aacDecConfiguration;
	typedef AACDecodeConfigPtr aacDecConfigurationPtr;
	typedef AACDecFrameInfo aacDecFrameInfo;




	typedef struct
{

	Word32 time_out[2][1024];

	adts_header adts;
    Word32 adts_header_present;
	Word16 rawDataBlk;
    Word32 adif_header_present;
    UWord32 sf_index;
    UWord32 object_type;
    Word32 frame;
	Word32 eleTagged;
	Word32 firstEleTag;

	/* for ER profiles */
	UWord8 aacSectionDataResilienceFlag;
    UWord8 aacScalefactorDataResilienceFlag;
    UWord8 aacSpectralDataResilienceFlag;
    UWord16 frameLength;

	/* for ER LD profiles */
	UWord16 ltp_lag[2];

    void *sample_buffer;
    Word32 window_shape_prev[MAX_CHANNELS];
    /* Configuration data */
    aacDecConfiguration config;
	/* filtbank window data */
	Word16 *long_window[2];
	Word16 *short_window[2];

	Word32 *ld_window[2];
	/* scratch memory */
	void *scratch_mem;
	/* for fft */
	void *fft_buf_ptr;

	Word32 *x_ptr;
	Word32 *y_ptr;

	Word32 *ltp_buffer;
	Word32 *pretwiddle1;
	Word32 *pretwiddle2;
	Word32 *pretwiddle3;
	Word32 *fourkbuffer;
	Word32 state;				/* used for pns decode */

	/* START_SBR_MODIF - Collin (25 - May - 2004) 
         *                 - Anshul Sharma (31-05-2004) // added SbrIndo ptr
         * Note: All SBR info stored here has to be stored
         *       for each element seperately
         */
    //SbrInfo *pSbrInfo[MAX_SYNTAX_ELEMENTS];
    UWord8 fr_ch_ele;
    UWord8 SbrAlloced[MAX_SYNTAX_ELEMENTS];
    UWord8 sbr_present_flag;
    UWord8 forceUpSampling; // for LFE
    
    /* Anshul: output buffer for SBR case */
	//Word32 mW32SbrTimeDomainOut[2][2];
    /* Anshul: output buffer for SBR case */
    
//    STATUS *SbrInfo;
    
    
	/* END_SBR_MODIF - Collin (25 - May - 2004) */

} AACDecodeState, *AACDecodeStatePtr;




	typedef AACDecodeState aacDecStruct;
	typedef AACDecodeStatePtr aacDecHandle;

	

	




	typedef struct SsbSipAudioAacDecoderStruct
	{
		// Internal Project Property
		// Pointer to respective state structure
		AACDecodeState *pSsbAudioAacDecoder;

		AACDecodeState *pvAudioAacDecoderPersist;
		void *pvAudioAacDecoderScratch;

		SsbSipAudioAacDecoderMemInfo_t   strtMemInfoPersist;
		SsbSipAudioAacDecoderMemInfo_t   strtMemInfoScratch;
		SsbSipAudioAacDecoderConfig_t    strtAacDecoderConfig;
		SsbSipAudioAacDecoderFrameInfo_t strtAacDecoderFrameInfo;

		// Array index for input/output buffers
		Int32 iInpIdx;
		Int32 iOutIdx;

		Int32 iSbrOutIdx;

		Int32 *piAudioAacDecoderBuffer[3]; // Added one output buffer for SBR output


	} SsbSipAudioAacDecoder_t;

	// Commands define for *Config() ApI function
#define SIP_AUDIO_AAC_DECODER_INPBUF_ADDR              0
#define SIP_AUDIO_AAC_DECODER_OUTBUF_ADDR              1
#define SIP_AUDIO_AAC_DECODER_PERSIST_MEM_PTR          2
#define SIP_AUDIO_AAC_DECODER_SCRATCH_MEM_PTR          3
#define SIP_AUDIO_AAC_DECODER_INIT                     4
#define SIP_AUDIO_AAC_DECODER_NUM_OF_PCM_OUTPUT_BITS   5
#define SIP_AUDIO_AAC_DECODER_PERSIST_MEM_INFO         6
#define SIP_AUDIO_AAC_DECODER_SCRATCH_MEM_INFO         7
#define SIP_AUDIO_AAC_DECODER_CONFIG                   8
#define SIP_AUDIO_AAC_DECODER_HEADER_DECODE            9
#define SIP_AUDIO_AAC_DECODER_SBR_OUTBUF_ADDR          10
	//HWCHO
#define SIP_AUDIO_AAC_DECODER_REINIT					11

#define SIP_AUDIO_AAC_DECODER_INVALID_INDEX_ERROR	   100
#define SIP_AUDIO_AAC_DECODER_INVALID_ADDR_ERROR       101
#define SIP_AUDIO_AAC_DECODER_INVALID_MEM_ALLOC_ERROR  102
#define SIP_AUDIO_AAC_DECODER_INVALID_FORMAT_ERROR     103
#define SIP_AUDIO_AAC_DECODER_INVALID_COMMAND_ERROR    104


#define MAIN 0
#define LC   1
#define SSR  2
#define LTP  3

typedef struct
{
	int HeaderPresent;
	int SamplingFrequency;
	int NoOfChannels;
	int iOutputFormat;
	int SBRFlag;
	int WaveHeader;
	int DownSampledMode;
	int Bytesconsumed;
	int error;
	int NoOfSamples;
}SbrConfig;


	//typedef unsigned char Uint8;
	//typedef short int Int16;

void AACPlus_decoder_INIT(SsbSipAudioAacDecoder_t *pObjAacDec,SbrConfig *SbrConfigHandle,unsigned char   *pubInpBuffer,Int16    *pvOutBuffer);

void AACPlus_decoder_DEINIT(SsbSipAudioAacDecoder_t *pObjAacDec);

int AACPlusDecodeMain(SsbSipAudioAacDecoder_t *pObjAacDec,SbrConfig *SbrConfigHandle, unsigned char   *pubInpBuffer, Int16 *pvOutBuffer);
int AACPlus_memory_INIT(SsbSipAudioAacDecoder_t *pObjAacDec, unsigned char *memptr, int size);



#ifdef __cplusplus
}
#endif



#endif