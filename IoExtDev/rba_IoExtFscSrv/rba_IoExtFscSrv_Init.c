/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscSrv.h"
#ifdef RBA_IOEXTFSCSRV_ACTIVE
#include "rba_IoExtFscSrv_Prv.h"

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCSRV_START_SEC_PBS_CLEARED_32
#include "rba_IoExtFscSrv_MemMap.h"
const rba_IoExtFscSrv_PbC_tst * rba_IoExtFscSrv_Pb_pcst;
#define RBA_IOEXTFSCSRV_STOP_SEC_PBS_CLEARED_32
#include "rba_IoExtFscSrv_MemMap.h"

#define RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_8
#include "rba_IoExtFscSrv_MemMap.h"
rba_IoExtFscSrv_stDriver_ten  rba_IoExtFscSrv_stDriver_en = RBA_IOEXTFSCSRV_STATE_POWER_ON;
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_8
#include "rba_IoExtFscSrv_MemMap.h"

#define RBA_IOEXTFSCSRV_START_SEC_VAR_INIT_32
#include "rba_IoExtFscSrv_MemMap.h"
uint32  rba_IoExtFscSrv_Error_u32 = 0;
#define RBA_IOEXTFSCSRV_STOP_SEC_VAR_INIT_32
#include "rba_IoExtFscSrv_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

/**
 *********************************************************************************************************************
 * \brief rba_IoExtFscSrv_Init - Select post build configuration set
 *
 *        The following scheduling order is mandatory:
 *        1  ) rba_IoExtFscSrv_Init      : select post build configuration set
 *        2  ) rba_IoExtFscSrv_Ini       : Initialize the chip register and microcode download
 *        3  ) rba_IoExtFscSrv_IniEnd1   : wait to synchronise to external clock
 *        4  ) rba_IoExtFscSrv_IniEnd2   : start microcode
 *        5a ) rba_IoExtFscSrv_Proc      : evaluate chip status
 *        5b ) several interfaces        : update different register/ram values
 *
 * \ingroup grp_Proc_Init
 *
 * \param [in] idxPB_cpu32
 *
 *********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
void rba_IoExtFscSrv_Init (const rba_IoExtFscSrv_ConfigType * idxPB_cpu32)
{
    Std_ReturnType                    staExec_en = E_NOT_OK;
    /* -------------------------------------------------------------------------------------------------- */

    /* Make sure we are called after power on */
    if(  ( RBA_IOEXTFSCSRV_STATE_POWER_ON == rba_IoExtFscSrv_stDriver_en )
       &&( NULL_PTR                       != idxPB_cpu32 )
      )
   {
        /* Check if given PB variant is valid */
        if ( RBA_IOEXTFSCSRV_NUM_PB > *idxPB_cpu32 )
        {
            /* setup configuration set pointer */
            rba_IoExtFscSrv_Pb_pcst = &rba_IoExtFscSrv_Pb_cast[*idxPB_cpu32];

            /* set init finished indication */
            rba_IoExtFscSrv_stDriver_en = RBA_IOEXTFSCSRV_STATE_INIT_DONE;

            staExec_en = E_OK;
        }
    }

    if ( E_OK != staExec_en )
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - selcted config set not known                                                                     */
        /* - interface called not after power on                                                              */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_INIT,
                                        RBA_IOEXTFSCSRV_ERROR_INIT_POS);
    }
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtFscSrv_MoInitCheck - check if given pointer is currently active post build set
 *
 * \param   idxPB_cpcu8     Pointer referring to a post-build config set.
 *
 * \return  E_OK            Post-build config set identified by the input pointer is identical to the active config set.
 *          E_NOT_OK        Post-build config set identified by the input pointer is not identical to the active config set
 *                          or is a NULL_PTR.
 **********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
Std_ReturnType rba_IoExtFscSrv_MoInitCheck( const rba_IoExtFscSrv_ConfigType* idxPB_cpcu8 )
{
    Std_ReturnType staExec_en = E_NOT_OK;

    if(   ( NULL_PTR                != idxPB_cpcu8 )
       && ( rba_IoExtFscSrv_Pb_pcst == &rba_IoExtFscSrv_Pb_cast[*idxPB_cpcu8] )
      )
    {
        /* Post-build config set identified by the input pointer is identical to the active config set */
        staExec_en = E_OK;
    }

    if ( E_OK != staExec_en )
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - selcted config set not known                                                                     */
        /* - interface called not after power on                                                              */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSrv_SetCommonError( RBA_IOEXTFSCSRV_SERVICE_ID_MOINITCHECK,
                                        RBA_IOEXTFSCSRV_ERROR_MOINITCHECK_POS);
    }

    return staExec_en;
}
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* RBA_IOEXTFSCSRV_ACTIVE */
#endif
