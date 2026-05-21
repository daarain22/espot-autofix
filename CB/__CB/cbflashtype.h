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
#ifndef __CBFLASHTYPE_H__
#define __CBFLASHTYPE_H__

/**
 * General return type for flash and erase operations on a flash type.
 */
typedef enum {
  CBFLASHTYPE_SUCCESS,/*!< The operation terminated successfully*/
  CBFLASHTYPE_PENDING,/*!< The operation takes more time to complete.*/
  CBFLASHTYPE_ERROR   /*!< An error occurred during the operation.*/
} CBFlashType_Success_t;

struct CBFlashBlock_Config_s;


/**
 * The general interface to a flash type / flash driver.
 * All functions need to be implemented by a concrete flash driver.
 */
typedef struct
{
  /**
   * Initialize a download on the area specified by the memory range given by start and len.
   */
  CBFlashType_Success_t (*flashProgStart)(struct CBFlashBlock_Config_s *block,uint32 address, uint32 len, boolean withValidMarkerFilter);
  /**
   * perform the download of the data to the memory range informed earlier by the flashProgStart function.
   * Preferably this function buffers the data in RAM and performs the writing in background later
   * (Asynchronous flashing) although this is not a must.
   */
  CBFlashType_Success_t (*flashProgDo)(uint8* data, uint32 len);
  /**
   * Finish the download to the earlier denoted memory range.
   */
  CBFlashType_Success_t (*flashProgEnd)(void);

  /**
   * Start the erase process on the memory range denoted by address and len.
   */
  CBFlashType_Success_t (*flashEraseStart)(uint32 address, uint32 len);
  /**
   * Poll the status of the earlier requested erasing process.
   */
  CBFlashType_Success_t (*flashEraseDo)(void);

  /**
   * Get the erase pattern of the flash type for patching of the validation patterns.
   */
  uint8 (*getErasePattern)(void);
} CBFlashType_Flash_t;

#endif
