/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef __CBFLASHTYPEFLS_H__
#define __CBFLASHTYPEFLS_H__

#include "rba_CBConf.h"
#include "CBFlashType.h"
#include "flashconfig.h"
#include "cbflashtypefls_debug.h"

/**
 * The hardware dependent page size of the programming Flash. 256 bytes can be flashed to P-Flash as a minimum.
 */
#define PROGRAMMINGPAGESIZE 256

extern CBFlashType_Flash_t CBFlashTypeFls;

#if (FLASHDRIVER_DECOMPRESSING_SUPPORT==TRUE)
extern CBFlashType_Flash_t CBFlashTypeFlsDecompressing;

#endif

#if FLASHDRIVER_ERROR_REASON_SUPPORTED
typedef enum
{
  CBFLASHTYPEFLS_ERRDET_NO_ERROR,
  CBFLASHTYPEFLS_ERRDET_ECUSECU_DATALISTENER,
  CBFLASHTYPEFLS_ERRDET_FLS_WRITE_ERROR,
  CBFLASHTYPEFLS_ERRDET_FLS_WRITE_ERROR_CALLBACK,
  CBFLASHTYPEFLS_ERRDET_FINISH_REQ_BUT_NOT_EMPTY_1,
  CBFLASHTYPEFLS_ERRDET_FINISH_REQ_BUT_NOT_EMPTY_2,
  CBFLASHTYPEFLS_ERRDET_HSM_END_1,
  CBFLASHTYPEFLS_ERRDET_TPROT_END_2,
  CBFLASHTYPEFLS_ERRDET_INVALID_PROGSTART,
  CBFLASHTYPEFLS_ERRDET_DECOMP_INVALID_PROGSTART,
  CBFLASHTYPEFLS_ERRDET_DECOMP_BLOCK_TOO_LONG,
  CBFLASHTYPEFLS_ERRDET_ECUSECUBLOCK_START,
  CBFLASHTYPEFLS_ERRDET_DECOMP_TPROT_START,
  CBFLASHTYPEFLS_ERRDET_CUSTOMER_SIGNATURE_BLOCK_START,
  CBFLASHTYPEFLS_ERRDET_CUSTOMER_SIGNATURE_DATALISTENER,
  CBFLASHTYPEFLS_ERRDET_CUSTOMER_SIGNATURE_BLOCK_END,
  CBFLASHTYPEFLS_ERRDET_ERASE_ERROR,
  CBFLASHTYPEFLS_ERRDET_ERASE_HSM_ERROR,
  CBFLASHTYPEFLS_ERRDET_DECOMP_NOT_EMPTY,
  CBFLASHTYPEFLS_ERRDET_DECOMP_TOKEN_ERROR,
  CBFLASHTYPEFLS_ERRDET_CALLBACK_CALLED_ERROR,
  CBFLASHTYPEFLS_ERRDET_ERRORCALLBACK_CALLED_ERROR,
  CBFLASHTYPEFLS_ERRDET_ERASESTART_NON_INACTIVE,
  CBFLASHTYPEFLS_ERRDET_ERASESTART_NOT_ACCEPTED_BY_DRIVER,
  CBFLASHTYPEFLS_ERRDET_WRITEERROR_BLOCKEND_FAILED
} CBFlashTypeFls_ErrorDetectionType;

extern CBFlashTypeFls_ErrorDetectionType CBFlashTypeFls_ErrorIndex;
#endif

/**
 * The states for the state machine of the CBFlashTypeFls flash driver.
 */
typedef enum
{
  CBFLASHTYPEFLS_INACTIVE,
  CBFLASHTYPEFLS_INIT_HSM,
  CBFLASHTYPEFLS_INIT_CUSTOMER_SIGNATURE,
  CBFLASHTYPEFLS_WAIT_FOR_HSM,
  CBFLASHTYPEFLS_IDLE,
  CBFLASHTYPEFLS_DATA_PROVIDED,
  CBFLASHTYPEFLS_DATA_WRITTEN,
  CBFLASHTYPEFLS_FINISH_REQUESTED,
  CBFLASHTYPEFLS_FINISH_WRITTEN,
  CBFLASHTYPEFLS_FINISH_CUSTOMER_SIGNATURE,
  CBFLASHTYPEFLS_FINISH_DONE,
#if (FLASHDRIVER_DECOMPRESSING_SUPPORT==TRUE)
  CBFLASHTYPEFLS_DECOMPRESS_INIT_HSM,
  CBFLASHTYPEFLS_DECOMPRESS_INIT_CUSTOMER_SIGNATURE,
  CBFLASHTYPEFLS_DECOMPRESS_WAIT_FOR_HSM,
  CBFLASHTYPEFLS_DECOMPRESS_IDLE,
  CBFLASHTYPEFLS_DECOMPRESS_STARTPAGE,
  CBFLASHTYPEFLS_DECOMPRESS_PAGEWRITTEN,
  CBFLASHTYPEFLS_DECOMPRESS_LASTPAGEWRITTEN,
  CBFLASHTYPEFLS_DECOMPRESS_FINISH_CUSTOMER_SIGNATURE,
#endif
  CBFLASHTYPEFLS_INNERPROG_START,
  CBFLASHTYPEFLS_INNERPROG_HASH_CUSTOMER,
  CBFLASHTYPEFLS_INNERPROG_WRITE,
  CBFLASHTYPEFLS_INNERPROG_DO,

  CBFLASHTYPEFLS_ERASE_START,
  CBFLASHTYPEFLS_ERASE_RUNNING,
  CBFLASHTYPEFLS_ERASE_OK,
  CBFLASHTYPEFLS_ERASE_ERROR,

  CBFLASHTYPEFLS_WRITE_ERROR
/*!<                                    --> CBFLASHTYPEFLS_WRITEERROR:      on any error of the driver */
} CBFlashTypeFls_BufferProcessing_t;

extern CBFlashTypeFls_BufferProcessing_t CBFlashTypeFls_processing;
extern CBFlashBlock_Config_t *currentBlock;
extern boolean CBFlashTypeFls_withValidMarkerFilter;
/*
 * global prototypes for access by the TPROT validator which is inseparable linked to TriCore flash
 *
 */
CBFlashType_Success_t CBFlashTypeFls_ProgStart(struct CBFlashBlock_Config_s *block, uint32 address, uint32 len, boolean withValidMarkerFilter);
CBFlashType_Success_t CBFlashTypeFls_ProgDo(uint8* data, uint32 len);
CBFlashType_Success_t CBFlashTypeFls_ProgEnd(void);

CBFlashType_Success_t CBFlashTypeFls_EraseStart(uint32 address, uint32 len);
CBFlashType_Success_t CBFlashTypeFls_EraseDo(void);
uint8 CBFlashTypeFls_GetErasePattern(void);

/**
 * \ingroup Processes
 * The ini process for this flash algorithm
 */
void CBFlashTypeFls_ini(void);
/**
 * \ingroup Processes
 * The main background process for this flash algorithm
 */
void CBFlashTypeFls_proc(void);

void CBFlashTypeFls_reini(void);

boolean CBFlashTypeFls_active(void);


/**
 * Callback from Fls on positive outcome of flash job
 */
//void CBFlashTypeFls_FlsJobEnd(void);
/**
 * * Callback from Fls on negative outcome of flash job
 */
//void CBFlashTypeFls_FlsJobError(void);


#if (FLASHDRIVER_DECOMPRESSING_SUPPORT==TRUE)
void CBFlashTypeFls_decomp_proc(void);
void CBFlashTypeFls_decomp_ini(void);
#endif


#if (FLASHDRIVER_DECOMPRESSING_SUPPORT==TRUE)

typedef enum
{
  DECOMP_INACTIVE,
  DECOMP_IDLE,
  DECOMP_DECOMPRESSING,
  DECOMP_END_DETECTED,
  DECOMP_ERROR
} decompStateType;

extern decompStateType decompState;
extern uint32 targetAddressDecomp;
extern uint8* decompBuffer;
extern uint32 targetAddressProg;
extern uint32 uncompressedMemorySize;
/* Buffer length for de-compressing mode:
 * - COMMUNICATIONBUFFERSIZE + 4 is the number of bytes on the input side to the de-compressing algorithm:
 *   The algorithm can unpack any element that has at least 4 bytes. By this the input buffer can be reduced always to
 *   four bytes or less before a new CBFlashTypeFlsDecompressing_ProgDo will be accepted.
 * - 2048: The look back window of the decompressing algorithm. Needs to be in RAM to ensure decompressing in
 *   parallel to flash write operations. Also this is the max number of bytes that a look back operation can create.
 * - PROGRAMMINGPAGESIZE: The block that falls just out of the look-back window. These bytes can finally be processed for flashing.
 */
#define DECOMP_LOOKBACKSIZE 2048
#define DECOMP_MAXCREATESIZE 2048
#define DECOMP_LONGEST_TOKEN_SIZE 5
#define DECOMP_OUTPUT_FLASHDRIVEROUTPUT_SIZE (PROGRAMMINGPAGESIZE)
#define DECOMP_INPUTBUFFER_SIZE (COMMUNICATIONBUFFERSIZE + DECOMP_LONGEST_TOKEN_SIZE)
#define DECOMP_OUTPUTBUFFER_SIZE ((DECOMP_LOOKBACKSIZE + DECOMP_MAXCREATESIZE) + DECOMP_OUTPUT_FLASHDRIVEROUTPUT_SIZE)
#define PROGRAMMING_TOTALBUFFER_SIZE (DECOMP_INPUTBUFFER_SIZE + DECOMP_OUTPUTBUFFER_SIZE)
#else
#define PROGRAMMING_TOTALBUFFER_SIZE (PROGRAMMINGPAGESIZE + COMMUNICATIONBUFFERSIZE)
#endif
extern uint8 CBFlashTypeFls_mainBuffer[PROGRAMMING_TOTALBUFFER_SIZE];
#endif

