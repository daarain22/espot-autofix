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
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_IoExtFscSps_Prv.h"

#ifdef RBA_IOEXTFSCSPS_GENERAL_DIO_STD_ON

#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) &&(  RBA_IOEXTFSCSPS_NUMIDX_DIO > 0 ) )

/**
 *********************************************************************************************************
 * \brief   rba_IoExtFscSps_DioSet_ViaBIT - set the Stage to the given value
 *
 *          This is done by setting the corresponding bit position in the control buffer.
 *          The control buffer is ber sequencer and hold bits for several stages which are controlled by this sequencer.
 *          The control buffer is sent to the sequencer each schedule of the process ( not immediate here ).
 *
 * \param   [in]  idSignal_u16  (e.g.: rba_IoExtFscSpsConf_rba_IoExtFscSps_SignalDio_<signalname> )
 * \param   [in]  stSignal_en   (e.g.: rba_IoSigDio_stActive_e , rba_IoSigDio_stIdle_e )
 *
 * \return  Std_ReturnType
 *********************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
Std_ReturnType rba_IoExtFscSps_DioSet_ViaBIT( rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                              rba_IoSigDio_stSignal_ten  stSignal_en
                                            )
{
    Std_ReturnType staExec_en = E_NOT_OK;
    /* ------------------------------------------------------------------------------------------ */

    /* no check of postbuild pointer required because it is already done in rba_IoExtFscSps_DioSet */
    /* no check of signal id         required because it is already done in rba_IoExtFscSps_DioSet */
    const rba_IoExtFscSps_DioFix_tst * const Dio_pcst = &rba_IoExtFscSps_PbPtr_pcst->Dio_cpcast[idSignal_u16];
          rba_IoExtFscSps_DevVar_tst * const Dev_pst  = &rba_IoExtFscSps_Dev_ast[Dio_pcst->idxDev_cu8];

    switch(stSignal_en)
    {
        case rba_IoSigDio_stIdle_e:

            /* set bit to switch off the stage - the bit will be transfered in next process schedule */
            SchM_Enter_rba_IoExtFscSps_GlobalVariables();
            Dev_pst->buffCtrlReg_u16 |= Dio_pcst->mskCtrlBit_cu16;
            SchM_Exit_rba_IoExtFscSps_GlobalVariables();

            staExec_en = E_OK;
            break;

        case rba_IoSigDio_stActive_e:

            /* clear bit to switch on the stage - the bit will be transfered in next process schedule  */
            SchM_Enter_rba_IoExtFscSps_GlobalVariables();
            Dev_pst->buffCtrlReg_u16 &= (uint16)~Dio_pcst->mskCtrlBit_cu16;
            SchM_Exit_rba_IoExtFscSps_GlobalVariables();

            staExec_en = E_OK;
            break;

        default:
            /* undefined signal state - set error bit */
            rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_DIOSET,
                                            RBA_IOEXTFSCSPS_ERROR_DIOSET_POS);
            break;
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"


//#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) &&(  RBA_IOEXTFSCSPS_NUMIDX_DIO > 0 ) )
#endif

//#ifdef RBA_IOEXTFSCSPS_GENERAL_DIO_STD_ON
#endif
