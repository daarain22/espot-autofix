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
 * $Namespace_:\Comp\Fls$
 * $Class_____:H$
 * $Name______:rba_FlsIfx$
 * $Variant___:AR40.2.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_FLSIFX_H                                 /* protect multiple includes              */
#define RBA_FLSIFX_H

/*!
 ***************************************************************************************************
 * \moduldescription
 *          Headerfile for LLD IFX Flash.
 *          Supported devices: TriCore TC27x and TC2Dx.
 *
 * \scope
 ***************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"
#include "Fls_Prv.h"


#ifdef RBA_FLSIFX_FLASH
/*
 ***************************************************************************************************
 * Externals
 ***************************************************************************************************
 */
extern  Fls_Rb_stLldCurrDoneRet_tst rba_FlsIfx_Erase(void);
extern  Fls_Rb_stLldCurrDoneRet_tst rba_FlsIfx_Prog(void);
extern  Fls_Rb_stReturn_ten rba_FlsIfx_Init(void);
extern  Fls_Rb_stReturn_ten rba_FlsIfx_Read(Fls_LengthType numBytes_uo);

#if (FLS_RB_BLANK_CHECK_API != FALSE)
extern  Fls_Rb_stReturn_ten rba_FlsIfx_BlankChk(Fls_LengthType numBytes_uo);
/* FLS_RB_BLANK_CHECK_API */
#endif

#if (FLS_COMPARE_API != FALSE)
extern  Fls_Rb_stReturn_ten rba_FlsIfx_Compare(Fls_LengthType numBytes_uo);
/* FLS_COMPARE_API */
#endif

/* IFX device type identifiers */
#if(RBA_FLS_HSM_ACTIVE == FALSE)
#define RBA_FLSIFX_DFLASH0          0x00        /* IFX DFLASH0 identifier */
#else
#define RBA_FLSIFX_DFLASH0_HSM      0x10        /* IFX HSM DFLASH identifier */
#endif
#define RBA_FLSIFX_PFLASH0          0x20        /* IFX PFLASH0 identifier */
#define RBA_FLSIFX_PFLASH1          0x21        /* IFX PFLASH1 identifier */

/* RBA_FLSIFX_FLASH */
#endif

/* RBA_FLSIFX_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
