/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#include "Eep.h"
#include "rba_EepAdaptDGS_Prv.h"
#include "Fee.h"


#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
/** ********************************************************************************************************************
 * \brief CallBack-Function of the adapter, called by Fee after finishing an request successfulls
 *
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void EepAdapt_JobFinished(void)
{
    /** check if the Eep waits till the read operation before an write operation has been finished */
    if (Eep_GlobVars_s.Eep_stWrOrder_e == EEP_WR_RD_WAIT_READ)
	{
        Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_RD_FINISHED;
    }
    /** check if the Eep waits till the write operation itself has been aborted */
    if (Eep_GlobVars_s.Eep_stWrOrder_e == EEP_WR_WAIT_WRITE)
	{
        Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_FINISHED;
    }
    /** check if the Eep waits till the read operation has been finished */
    if (Eep_GlobVars_s.Eep_stRdOrder_e == EEP_RD_WAIT_READ)
        {
            /* if the last read block was invalidated, this is fine from FEE point of view, but for Eep Adapter it has to be
             * handeled as error (e.g. invalidation of Envram afer SW update) */
            if (Fee_Rb_GetAdapterJobResult() == MEMIF_BLOCK_INVALID){
                /* block was invalidated --> from adapter point of view an error */
                Eep_GlobVars_s.Eep_stRdOrder_e = EEP_RD_ERROR;
            }else{
                /* block is valid */
                Eep_GlobVars_s.Eep_stRdOrder_e = EEP_RD_FINISHED;
            }
        }
    /** check if the Eep waits till the invalidate operation has been finished */
    if (Eep_GlobVars_s.Eep_stInvOrder_e == EEP_INV_WAIT)
	{
        Eep_GlobVars_s.Eep_stInvOrder_e = EEP_INV_FINISHED;
    }
}

/** ********************************************************************************************************************
 * \brief CallBack-Function of the adapter, called by Fee after finishing an request with an error
 *
 * This function is called by Fee if a request (Fee_Read, Fee_Write or Fee_Invalidate) was aborted because of an error.
 *
 * \param   none
 * \return  none
 ******************************************************************************************************************** */
void EepAdapt_JobError(void)
{
    /** check if the Eep waits till the read operation before an write operation has been finished */
    if (Eep_GlobVars_s.Eep_stWrOrder_e == EEP_WR_RD_WAIT_READ)
	{
        Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_PREP_ERROR_HEALING;
    }
    /** check if the Eep waits till the read operation before an write operation has been aborted */
    if (Eep_GlobVars_s.Eep_stWrOrder_e == EEP_WR_WAIT_WRITE)
	{
        Eep_GlobVars_s.Eep_stWrOrder_e = EEP_WR_ERROR;
    }
    /** check if the Eep waits till the read operation has been finished */
    if (Eep_GlobVars_s.Eep_stRdOrder_e == EEP_RD_WAIT_READ)
	{
        Eep_GlobVars_s.Eep_stRdOrder_e = EEP_RD_ERROR;
    }
    /** check if the Eep waits till the invalidate operation has been finished */
    if (Eep_GlobVars_s.Eep_stInvOrder_e == EEP_INV_WAIT)
	{
        Eep_GlobVars_s.Eep_stInvOrder_e = EEP_INV_ERROR;
    }
}
#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
