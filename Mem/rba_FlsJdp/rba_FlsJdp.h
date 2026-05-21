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
 * $Name______:rba_FlsJdp$
 * $Variant___:AR40.2.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_FLSJDP_H                                 /* protect multiple includes              */
#define RBA_FLSJDP_H

/*!
 ***************************************************************************************************
 * \moduldescription
 *          Headerfile for JDP McKinley Flash.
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

#ifdef RBA_FLSJDP_FLASH
/*
 ***************************************************************************************************
 * Externals
 ***************************************************************************************************
 */
extern  Fls_Rb_stLldCurrDoneRet_tst rba_FlsJdp_Erase(void);
extern  Fls_Rb_stLldCurrDoneRet_tst rba_FlsJdp_Prog(void);
extern  Fls_Rb_stReturn_ten rba_FlsJdp_Init(void);
extern  Fls_Rb_stReturn_ten rba_FlsJdp_Read(Fls_LengthType numBytes_uo);

#if (FLS_COMPARE_API != FALSE)
extern  Fls_Rb_stReturn_ten rba_FlsJdp_Compare(Fls_LengthType numBytes_uo);
/* FLS_COMPARE_API */
#endif

#if (FLS_RB_BLANK_CHECK_API != FALSE)
extern Fls_Rb_stReturn_ten rba_FlsJdp_BlankCheck(Fls_LengthType numBytes_uo);
#endif

/* RBA_FLSJDP_FLASH */
#endif

/* RBA_FLSJDP_H */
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
