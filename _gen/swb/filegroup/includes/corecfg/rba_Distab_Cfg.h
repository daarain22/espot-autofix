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
</RBHead>*/

#ifndef RBA_DISTAB_CFG_H
#define RBA_DISTAB_CFG_H

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define RBA_DISTAB_WRITE_LOCAL 0
#define RBA_DISTAB_WRITE_EDRAM 1
#define RBA_DISTAB_V13 0
#define RBA_DISTAB_V17 1
/* Generated defines */
#define RBA_DISTAB_VERSION_INFO_API STD_ON                 
#define RBA_DISTAB_DEV_ERROR_DETECT STD_ON                 
#define RBA_DISTAB_ASMCOPY_ENABLE   STD_OFF                
#define RBA_DISTAB_TESTCOMPILE      STD_OFF                
#define RBA_DISTAB_SVBB_ENABLE      STD_OFF                
#define RBA_DISTAB_TBM_ENABLE       STD_OFF                
#define RBA_DISTAB_ECU_ID           128                    
#define RBA_DISTAB_WRITE_LOC        RBA_DISTAB_WRITE_EDRAM 
#define RBA_DISTAB_TYPE             RBA_DISTAB_V17         



#define RBA_DISTAB_ENABLE


#define RBA_DISTAB_MEMMAP_H                   "rba_Distab_Cfg_MemMap.h"

# ifdef RBA_DISTAB_ENABLE

/* trigger priority number of first regular (= non SVBB) raster */
#define RBA_DISTAB_TRIGGER_PRIO_START    24uL
#define RBA_DISTAB_NUM_RASTER        3

/* Configuration is done in bytes, array is defined as uint32 */
#define RBA_DISTAB_EVENTCONFIGAREA_SIZE        (12336/4)
#define RBA_DISTAB_EVENTOUTPUTAREA_SIZE        (3096/4)

#define RBA_DISTAB_RASTER_SEG1  1
#define RBA_DISTAB_RASTER_T10MS  2
#define RBA_DISTAB_RASTER_T100MS  3


/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
#  if (RBA_DISTAB_TYPE == RBA_DISTAB_V13)
/* contents of structure must not be referenced from outside. May change without notice! */
typedef struct
{
    const rba_Distab_V13_tst* Distab_Info_pcst;
    uint8*              Channel_pu8;
    uint16              numPointer_u16;
    uint16              numChannelBytes_u16;
    uint8*              stValid_pu8;
    uint8               Trigger_u8;     /* Trigger number for ETKS. No trigger: 0xFF */
} rba_Distab_Info_tst;
#  endif
/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/
#  if (RBA_DISTAB_TYPE == RBA_DISTAB_V13)

#define RBA_DISTAB_START_SEC_CONST_32
#include RBA_DISTAB_MEMMAP_H

extern const rba_Distab_Info_tst rba_Distab_Info_cast[RBA_DISTAB_NUM_RASTER];
extern const rba_Distab_BypReadInfo_tst rba_Distab_BypReadInfo_cast[RBA_DISTAB_NUM_RASTER];

#define RBA_DISTAB_STOP_SEC_CONST_32
#include RBA_DISTAB_MEMMAP_H

#  endif

/*
 **********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************
*/
#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

extern void rba_Distab_Seg1_Proc(void);
extern void rba_Distab_T10ms_Proc(void);
extern void rba_Distab_T100ms_Proc(void);


#define  RBA_DISTAB_STOP_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/* RBA_DISTAB_ENABLE */
# endif

/* RBA_DISTAB_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
