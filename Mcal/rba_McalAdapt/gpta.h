/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Misc\rba_McalAdapt$
 * $Class_____:H$
 * $Name______:gpta$
 * $Variant___:AR40.1.2.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef GPTA_H
#define GPTA_H


/**
 ***************************************************************************************************
 * \moduledescription
 *                      GPTA - General Purpose Timer Array
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Re-Export Section: include structural comp header if necessary (this should be an exception)
 ***************************************************************************************************
 */
#include "rba_Gtm.h"
#include "cpu.h"    // also imports Mcu.h
#include "rba_McalAdapt_GptaConf.h"


/* TOG evaluation                                                                                 */
#define GPTA_TOG_LEVEL_POS     0
#define GPTA_TOG_LEVEL_LEN     1
#define GPTA_TOG_NEWDATA_POS   1
#define GPTA_TOG_NEWDATA_LEN   1
#define GPTA_TOG_TIMEOUT_POS   2
#define GPTA_TOG_TIMEOUT_LEN   1
#define GPTA_TOG_INITERR_POS   3
#define GPTA_TOG_INITERR_LEN   1


typedef struct
{
    uint32 tiRefTog_u32;                /* reference time      */
    uint32 tiTempTog_u32;               /* temparature time    */
    uint32 tiHtgTog_u32;                /* heating time        */
    uint32 tiClgTog_u32;                /* cooling time        */
    uint16 stTog_u16;                   /* status bitfield     */
} Gpta_TogResult_t;

/* TOG evaluation prototypes                                                                      */
extern void Gpta_GetTog(Gpta_TogResult_t* xRslt_ps, uint8 tiTout_u8);
extern void Gpta_TogEval(void);
extern void Gpta_Tog_Ini(void);

extern uint32 Gpta_tiTogHi_u32;
extern uint32 Gpta_tiTogLo_u32;


extern          uint32             Gpta_tiRefTog_u32;
extern          uint32             Gpta_tiTempTog_u32;
extern          uint32             Gpta_tiHtgTog_u32;
extern          uint32             Gpta_tiClgTog_u32;
extern          uint32             Gpta_tiSymLst_u32;
extern          uint32             Gpta_tiUpdLst_u32;
extern          uint8              Gpta_ctTimeTemp_u8;
extern          uint8              Gpta_ctTimeRef_u8;
#if ( GPTA_TOGSEL_SC != FALSE )
extern          uint8              Gpta_ctTogConSym_u8;
#endif
extern          boolean            Gpta_swNewTogData_b;
extern          boolean            Gpta_swToutEvt_b;



/* GPTA_H                                                                                        */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.1.2.0; 1     07.11.2013 GS72FE
 *   AR40.1.2.0
 * 
 * AR40.1.2.0; 0     22.10.2013 WIP2FE
 *   change bool to boolean
 * 
 * AR40.1.0.0; 1     22.10.2013 WIP2FE
 *   change bool to boolean
 * 
 * AR40.1.0.0; 0     11.07.2013 WIP2FE
 *   release
 * 
 * AR40.0.6.0; 0     28.02.2013 WIP2FE
 *   P_AR40.0.6.0
 * 
 * AR40.0.4.0; 0     03.09.2012 GS72FE
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:gpta$
 **********************************************************************************************************************
</BASDKey>*/
