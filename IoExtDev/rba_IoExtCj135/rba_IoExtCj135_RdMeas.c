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
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

/*
 **********************************************************************************************************************
 * Local function declaration
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

static FUNC(void, RBA_IOEXTCJ135_CODE)           rba_IoExtCj135_Expand13BitTo16Bit( volatile uint16* val_cpu16
                                                                                   ,const uint8 numVal_cu8
                                                                                  );

static FUNC(void, RBA_IOEXTCJ135_CODE)           rba_IoExtCj135_Expand14BitTo16Bit( volatile uint16* valCompl_cpu16
                                                                                   ,const uint8 numVal_cu8
                                                                                  );
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/**
 **********************************************************************************************************************
 *
 *    Sub function for evaluation of read RAM sequence at operation mode SWITCHON of CJ135.
 * \n The function copies the raw values of the CJ135 RAM into the arrays for the
 *    different measurement values depending on the operation mode of CJ135 device.
 *
 * \param[out]   *addr_cpu16       Pointer to read value buffer
 * \param[in]    ramIdx_en         RAM Value (index) to be read
 * \param[in]    idxDev_cu8        Index of selected device
 * \param[in]    idxEvalRamBuf_cu8 Index of Buffer with readable values
 * \return       uint8             Number of values what have been read
 **********************************************************************************************************************
 */
FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_SwtOn( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                 ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                 ,const uint8 idxEvalRamBuf_cu8
                                                                 ,const uint8 idxDev_cu8
                                                                )
{
    rba_IoExtCj135_RamMapSwtOn_tst *ramMap_pst   = NULL_PTR;
    uint16                          optBits_u16  = 0;
    uint8                           numValues_u8 = 1;
    boolean                         stRamFail_b  = FALSE;

    /* load the address to the read RAM buffer to the temporary variable be aware that the answer of a read command */
    /* is delayed by 1 transmission (!) and that at read RAM sequence first the MODE register is read for getting   */
    /* the state of the take data bit (is take data cycle finished ?). At this mode the temporary pointer to RAM is */
    /* a void* pointer because two different RAM maps (depending on ASIC step) may be used. Before usage the void*  */
    /* pointer must be casted to the correct type.                                                                  */

    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
       It is ensured that the pointers fit together                                        */
    ramMap_pst = (rba_IoExtCj135_RamMapSwtOn_tst*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxEvalRamBuf_cu8].rx_au16[1];

    /* get the OPT bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uipe value was measured     */
    /* (Uipe, Uoffipe1, Uoffipe2 and Urie(LN), Uoffvcci1, Uoffvcci2)          */
    optBits_u16 = ( (ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_OPT_MSK) >> RBA_IOEXTCJ135_OPT_REG_POS);

    /******************************************************************/
    /* MODE register value at RAM address 0; operation mode: SWITCHON */
    /******************************************************************/
    if(ramIdx_en == RBA_IOEXTCJ135_MEAS_MODE_E)
    {
        *addr_cpu16 = ramMap_pst->Mode_u16;
    }
    /********************************************************/
    /* Status word 1 value at RAM; operation mode: SWITCHON */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD1_E)
    {
        *addr_cpu16 = ramMap_pst->State01_u16;
    }
    /********************************************************/
    /* Status word 2 value at RAM; operation mode: SWITCHON */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD2_E)
    {
        *addr_cpu16 = ramMap_pst->State02_u16;
    }
    /********************************************************/
    /* Status word 3 value at RAM; operation mode: SWITCHON */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD3_E)
    {
        *addr_cpu16 = ramMap_pst->State03_u16;
    }
    else
    {
        numValues_u8 = 0;
    }

    /*Check if RAM failure exists */
    if(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].stflags_u8
                                   ,RBA_IOEXTCJ135_RAMBNK_STFAILURE
                                  )
      )
    {
        stRamFail_b = TRUE;
    }
    /*Check if RAM failure exists and if ramIdx_en belongs to measurement values (not mode or status words).*/
    if ( (stRamFail_b == FALSE ) && (numValues_u8 == 0))
    {
        /* Other measurement values are accessible only if ram failure is not seen.*/
        /* If the ramIdx_en belongs to the mode or status words , then no need to check for measurement
           values.*/
        switch(ramIdx_en)
        {
            /*******************************************/
            /* voltage ? Uipe; operation mode SWITCHON */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UIPE_E:
            {
                *addr_cpu16 = ramMap_pst->Uipe01_u16;
                numValues_u8 = 1;
            }
            break;

            /******************************************/
            /* voltage ? Ug0; operation mode SWITCHON */
            /******************************************/
            case RBA_IOEXTCJ135_MEAS_UG0_E:
            {
                *addr_cpu16 = ramMap_pst->Ug001_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ug0a; operation mode SWITCHON */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UG0A_E:
            {
                *addr_cpu16 = ramMap_pst->Ug0a01_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ug0i; operation mode SWITCHON */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UG0I_E:
            {
                *addr_cpu16= ramMap_pst->Ug0i01_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ug0e; operation mode SWITCHON */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UG0E_E:
            {
                *addr_cpu16 = ramMap_pst->Ug0e01_u16;
                numValues_u8 = 1;
            }
            break;

            /**********************************************************/
            /* pump voltage current less Up0; operation mode SWITCHON */
            /**********************************************************/
            case RBA_IOEXTCJ135_MEAS_UP0_E:
            {
                /* The position of UREF1 at RAM is different, depending on the ASIC step of CJ135  */
                if(rba_IoExtCj135_IsBAStep(idxDev_cu8))
                {
                    *addr_cpu16 = ramMap_pst->Up001_u16;
                }
                else
                {
                    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                       It is ensured that the pointers fit together */
                    *addr_cpu16 = ((rba_IoExtCj135_RamMapSwtOnCAStep_tst*)ramMap_pst)->Up001_u16;
                }
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Uria; operation mode SWITCHON */
            /* evaluation depends on ASIC step         */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_URIA_E:
            {
                /* For devices with ASIC step C1 (metal fix) the URIA measurement depends on the OPT bit field */
                /* for other devices the URIA measurement is done always         */
                if(   (   (rba_IoExtCj135_IsCAStep(idxDev_cu8))
                       && (optBits_u16 == 0)
                      )
                   || (rba_IoExtCj135_IsBAStep(idxDev_cu8))
                  )
                {
                    /* The RAM position depends on the ASIC step */
                    if(rba_IoExtCj135_IsCAStep(idxDev_cu8))
                    {
                        /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                           It is ensured that the pointers fit together */
                        *addr_cpu16 = ((rba_IoExtCj135_RamMapSwtOnCAStep_tst*)ramMap_pst)->Uria01Uoffvcci201_u16;
                    }
                    else
                    {
                        *addr_cpu16 = ramMap_pst->Uria01_u16;
                    }
                    /* Only if optBits_u16 == 0 for C1 sample, the value is received. hence
                       the next two statements should be inside the If condition.*/
                    numValues_u8 = 1;
                } /* end if condition - revision type */
            }
            break;

            /***********************************************/
            /* voltage ? Uoffgnd1; operation mode SWITCHON */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFGND1_E:
            {
                /* The position of UREF1 at RAM is different, depending on the ASIC step of CJ135  */
                if(rba_IoExtCj135_IsBAStep(idxDev_cu8))
                {
                    *addr_cpu16 = ramMap_pst->Uoffgnd101_u16;
                }
                else
                {
                    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                       It is ensured that the pointers fit together */
                    *addr_cpu16 = ((rba_IoExtCj135_RamMapSwtOnCAStep_tst*)ramMap_pst)->Uoffgnd101_u16;
                }
                numValues_u8 = 1;
            }
            break;

            /***********************************************/
            /* voltage ? Uoffgnd2; operation mode SWITCHON */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFGND2_E:
            {
                *addr_cpu16 = ramMap_pst->Uoffgnd201_u16;
                numValues_u8 = 1;
            }
            break;

            /***********************************************/
            /* voltage ? Uoffgnd3; operation mode SWITCHON */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFGND3_E:
            {
                *addr_cpu16 = ramMap_pst->Uoffgnd301_u16;
                numValues_u8 = 1;
            }
            break;

            /********************************************/
            /* voltage ? Uref1; operation mode SWITCHON */
            /* Position in RAM depends on ASIC step     */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UREF1_E:
            {
                /* The position of UREF1 at RAM is different, depending on the ASIC step of CJ135 */
                if(rba_IoExtCj135_IsBAStep(idxDev_cu8))
                {
                    *addr_cpu16 = ramMap_pst->Uref101_u16;
                }
                else
                {
                    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                       It is ensured that the pointers fit together */
                    *addr_cpu16 = ((rba_IoExtCj135_RamMapSwtOnCAStep_tst*)ramMap_pst)->Uref101_u16;
                }
                numValues_u8 = 1;
            }
            break;

            /*********************************************/
            /* voltage ? Uref21; operation mode SWITCHON */
            /*********************************************/
            case RBA_IOEXTCJ135_MEAS_UREF21_E:
            {
                *addr_cpu16 = ramMap_pst->Uref2101_u16;
                numValues_u8 = 1;
            }
            break;

            /*********************************************/
            /* voltage ? Uref22; operation mode SWITCHON */
            /*********************************************/
            case RBA_IOEXTCJ135_MEAS_UREF22_E:
            {
                *addr_cpu16 = ramMap_pst->Uref2201_u16;
                numValues_u8 = 1;
            }
            break;

            /********************************************/
            /* voltage ? Uref3; operation mode SWITCHON */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UREF3_E:
            {
                *addr_cpu16 = ramMap_pst->Uref301_u16;
                numValues_u8 = 1;
            }
            break;

            /***********************************************/
            /* voltage ? Uoffvcc1; operation mode SWITCHON */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFVCC1_E:
            {
                *addr_cpu16 = ramMap_pst->Uoffvcc101_u16;
                numValues_u8 = 1;
            }
            break;

            /***********************************************/
            /* voltage ? Uoffvcc2; operation mode SWITCHON */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFVCC2_E:
            {
                *addr_cpu16 = ramMap_pst->Uoffvcc201_u16;
                numValues_u8 = 1;
            }
            break;

            /***********************************************/
            /* voltage ? Uoffvcc3; operation mode SWITCHON */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFVCC3_E:
            {
                *addr_cpu16 = ramMap_pst->Uoffvcc301_u16;
                numValues_u8 = 1;
            }
            break;

            /**********************************************/
            /* voltage ? Uoffmes; operation mode SWITCHON */
            /**********************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFMES_E:
            {
                *addr_cpu16 = ramMap_pst->Uoffmes01_u16;
                numValues_u8 = 1;
            }
            break;

            /*********************************************/
            /* voltage ? Uipcal; operation mode SWITCHON */
            /*********************************************/
            case RBA_IOEXTCJ135_MEAS_UIPCAL_E:
            {
                addr_cpu16[0] = ramMap_pst->Uipcal01_u16;
                addr_cpu16[1] = ramMap_pst->Uipcal02_u16;
                addr_cpu16[2] = ramMap_pst->Uipcal03_u16;
                addr_cpu16[3] = ramMap_pst->Uipcal04_u16;
                addr_cpu16[4] = ramMap_pst->Uipcal05_u16;
                addr_cpu16[5] = ramMap_pst->Uipcal06_u16;
                addr_cpu16[6] = ramMap_pst->Uipcal07_u16;
                addr_cpu16[7] = ramMap_pst->Uipcal08_u16;
                numValues_u8 = 8;
            }
            break;

            /***********************************************/
            /* voltage ? Uipcalav; operation mode SWITCHON */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_UIPCALAV_E:
            {
                *addr_cpu16 = ramMap_pst->Uipcalav01_u16;
                numValues_u8 = 1;
            }
            break;

            /******************************************/
            /* voltage ? Ugk; operation mode SWITCHON */
            /******************************************/
            case RBA_IOEXTCJ135_MEAS_UGK_E:
            {
                addr_cpu16[0] = ramMap_pst->Ugk01_u16;
                addr_cpu16[1] = ramMap_pst->Ugk02_u16;
                addr_cpu16[2] = ramMap_pst->Ugk03_u16;
                addr_cpu16[3] = ramMap_pst->Ugk04_u16;
                addr_cpu16[4] = ramMap_pst->Ugk05_u16;
                addr_cpu16[5] = ramMap_pst->Ugk06_u16;
                addr_cpu16[6] = ramMap_pst->Ugk07_u16;
                addr_cpu16[7] = ramMap_pst->Ugk08_u16;
                numValues_u8 = 8;
            }
            break;

            /********************************************/
            /* voltage ? Ugkav; operation mode SWITCHON */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UGKAV_E:
            {
                *addr_cpu16 = ramMap_pst->Ugkav01_u16;
                numValues_u8 = 1;
            }
            break;

            /************************************************/
            /* voltage ? Uoffvcci1; operation mode SWITCHON */
            /* evaluation depends on ASIC step              */
            /************************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFVCCI1_E:
            {
                /* This measurement value does ONLY exist at ASIC step C1 (CA) */
                /* and ONLY when value of bit field OPT is equal 2 */
                if(   (rba_IoExtCj135_IsCAStep(idxDev_cu8))
                   && (optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFVCCI1_VAL)
                  )
                {
                    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                       It is ensured that the pointers fit together */
                    *addr_cpu16 = ((rba_IoExtCj135_RamMapSwtOnCAStep_tst*)ramMap_pst)->Uria01Uoffvcci201_u16;
                    numValues_u8 = 1;
                } /* end if condition - revision type and OPT value for UOFFVCCI2 */
            }
            break;

            /************************************************/
            /* voltage ? Uoffvcci2; operation mode SWITCHON */
            /* evaluation depends on ASIC step              */
            /************************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFVCCI2_E:
            {
                /* This measurement value does ONLY exist at ASIC step C1 (CA) */
                /* and ONLY when value of bit field OPT is equal 2 */
                if(   (rba_IoExtCj135_IsCAStep(idxDev_cu8))
                   && (optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFVCCI2_VAL)
                  )
                {
                    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
                       It is ensured that the pointers fit together */
                    *addr_cpu16 = ((rba_IoExtCj135_RamMapSwtOnCAStep_tst*)ramMap_pst)->Uria01Uoffvcci201_u16;
                    numValues_u8 = 1;
                } /* end if condition - revision type and OPT value for UOFFVCCI2 */
            }
            break;

            default:
            {
                /* no value for this measurement mode present set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS,RBA_IOEXTCJ135_E_PARAM_RANGE,idxDev_cu8)
            }
            break;

        }/*End of switch(ramIdx_en)*/

        /* in case values have been assigned */
        if(numValues_u8 > 0)
        {
            /* check parity of received values */
            rba_IoExtCj135_Expand13BitTo16Bit(addr_cpu16, numValues_u8);
        }

    } /*end of if RAM failure does not exist and
       if ramIdx_en belongs to measurement values (not mode or status words).*/

    return(numValues_u8);
} /* end of function rba_IoExtCj135_EvalRamSeq_SwtOn */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    Sub function for evaluation of read RAM sequence at operation mode WARMUP of CJ135.
 * \n The function copies the raw values of the CJ135 RAM into the arrays for the
 *    different measurement values depending on the operation mode of CJ135 device.
 *
 * \param[out]   *addr_cpu16       Pointer to read value buffer
 * \param[in]    ramIdx_en         RAM Value (index) to be read
 * \param[in]    idxDev_cu8        Index of selected device
 * \param[in]    idxEvalRamBuf_cu8 Index of Buffer with readable values
 * \return       uint8             Number of values what have been read
 **********************************************************************************************************************
 */
FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_WrmUp( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                 ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                 ,const uint8 idxEvalRamBuf_cu8
                                                                 ,const uint8 idxDev_cu8
                                                                )
{
    rba_IoExtCj135_RamMapWrmUp_tst *ramMap_pst   = NULL_PTR;
    uint16                          offBits_u16  = 0;
    uint16                          refBits_u16  = 0;
    uint8                           numValues_u8 = 1;
    boolean                         stRamFail_b  = FALSE;

    /* load the address to the read RAM buffer to the temporary variable         */
    /* be aware that the answer of a read command is delayed by 1 transmission ! */
    /* and that at the read RAM sequence at first the MODE register is read for  */
    /* detecting the state of the take data bit (is take data cycle finished ?)  */

    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
       It is ensured that the pointers fit together            */
    ramMap_pst = (rba_IoExtCj135_RamMapWrmUp_tst*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxEvalRamBuf_cu8].rx_au16[1];

    /* get the REF bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uref value was measured
       (Uref1, Uref21, Uref22, Uref3) */
    refBits_u16 = ( (ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_REF_MSK) >> RBA_IOEXTCJ135_REF_REG_POS);

    /* get the OFF bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uoff value was measured   */
    /* (Uoffgnd1, Uoffgnd2, Uoffgnd3, Uoffvcc1, Uoffvcc2, Uoffvcc3)          */
    offBits_u16 = ( (ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_OFF_MSK) >> RBA_IOEXTCJ135_OFF_REG_POS);

    /******************************************************************/
    /* MODE register value at RAM address 0; operation mode: WARMUP */
    /******************************************************************/
    if(ramIdx_en == RBA_IOEXTCJ135_MEAS_MODE_E)
    {
        *addr_cpu16 = ramMap_pst->Mode_u16;
    }
    /********************************************************/
    /* Status word 1 value at RAM; operation mode: WARMUP   */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD1_E)
    {
        *addr_cpu16 = ramMap_pst->State01_u16;
    }
    /********************************************************/
    /* Status word 2 value at RAM; operation mode: WARMUP   */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD2_E)
    {
        *addr_cpu16 = ramMap_pst->State02_u16;
    }
    /********************************************************/
    /* Status word 3 value at RAM; operation mode: WARMUP   */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD3_E)
    {
        *addr_cpu16 = ramMap_pst->State03_u16;
    }
    else
    {
        numValues_u8 = 0;
    }

    /*Check if RAM failure exists */
    if(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].stflags_u8
                                   ,RBA_IOEXTCJ135_RAMBNK_STFAILURE
                                  )
      )
    {
        stRamFail_b = TRUE;
    }

    /*Check if RAM failure exists and if ramIdx_en belongs to measurement values (not mode or status words).*/
    if ((stRamFail_b == FALSE ) && (numValues_u8 == 0))
    {/* Other measurement values are accessible only if ram failure is not seen.*/
     /* If the ramIdx_en belongs to the mode or status words , then no need to check for measurement
        values.*/
        switch(ramIdx_en)
        {
            /**********************************************************/
            /* nernst voltage current less Un0; operation mode WARMUP */
            /* contains values Un0WL                                  */
            /**********************************************************/
            case RBA_IOEXTCJ135_MEAS_UN0_E:
            {
                addr_cpu16[0]  = ramMap_pst->Un0WL01_u16;
                addr_cpu16[1]  = ramMap_pst->Un0WL02_u16;
                addr_cpu16[2]  = ramMap_pst->Un0WL03_u16;
                addr_cpu16[3]  = ramMap_pst->Un0WL04_u16;
                addr_cpu16[4]  = ramMap_pst->Un0WL05_u16;
                addr_cpu16[5]  = ramMap_pst->Un0WL06_u16;
                addr_cpu16[6]  = ramMap_pst->Un0WL07_u16;
                addr_cpu16[7]  = ramMap_pst->Un0WL08_u16;
                addr_cpu16[8]  = ramMap_pst->Un0WL09_u16;
                addr_cpu16[9]  = ramMap_pst->Un0WL10_u16;
                addr_cpu16[10] = ramMap_pst->Un0WL11_u16;
                addr_cpu16[11] = ramMap_pst->Un0WL12_u16;
                addr_cpu16[12] = ramMap_pst->Un0WL13_u16;
                addr_cpu16[13] = ramMap_pst->Un0WL14_u16;
                addr_cpu16[14] = ramMap_pst->Un0WL15_u16;
                numValues_u8 = 15;
            }
            break;

            /*****************************************/
            /* voltage ? Uria; operation mode WARMUP */
            /*****************************************/
            case RBA_IOEXTCJ135_MEAS_URIA_E:
            {
                *addr_cpu16 = ramMap_pst->Uria01_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? UrieWL; operation mode WARMUP */
            /* contains values UrieWL                  */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_URIE_E:
            {
                *addr_cpu16 = ramMap_pst->UrieWL01_u16;
                numValues_u8 = 1;
            }
            break;

            /****************************************/
            /* voltage ? Ug0; operation mode WARMUP */
            /****************************************/
            case RBA_IOEXTCJ135_MEAS_UG0_E:
            {
                *addr_cpu16 = ramMap_pst->Ug001_u16;
                numValues_u8 = 1;
            }
            break;

            /*********************************************************/
            /* pump voltage current less Up0; operation mode: WARMUP */
            /* contains values: Up00                                 */
            /*********************************************************/
            case RBA_IOEXTCJ135_MEAS_UP0_E:
            {
                addr_cpu16[0]  = ramMap_pst->Up0001_u16;
                addr_cpu16[1]  = ramMap_pst->Up0002_u16;
                addr_cpu16[2]  = ramMap_pst->Up0003_u16;
                addr_cpu16[3]  = ramMap_pst->Up0004_u16;
                addr_cpu16[4]  = ramMap_pst->Up0005_u16;
                addr_cpu16[5]  = ramMap_pst->Up0006_u16;
                addr_cpu16[6]  = ramMap_pst->Up0007_u16;
                addr_cpu16[7]  = ramMap_pst->Up0008_u16;
                addr_cpu16[8]  = ramMap_pst->Up0009_u16;
                addr_cpu16[9]  = ramMap_pst->Up0010_u16;
                addr_cpu16[10] = ramMap_pst->Up0011_u16;
                addr_cpu16[11] = ramMap_pst->Up0012_u16;
                addr_cpu16[12] = ramMap_pst->Up0013_u16;
                addr_cpu16[13] = ramMap_pst->Up0014_u16;
                addr_cpu16[14] = ramMap_pst->Up0015_u16;
                numValues_u8 = 15;
            }
            break;

            /*****************************************/
            /* voltage ? Ug0i; operation mode WARMUP */
            /*****************************************/
            case RBA_IOEXTCJ135_MEAS_UG0I_E:
            {
                *addr_cpu16= ramMap_pst->Ug0i01_u16;
                numValues_u8 = 1;
            }
            break;

            /*****************************************/
            /* voltage ? Ug0e; operation mode WARMUP */
            /*****************************************/
            case RBA_IOEXTCJ135_MEAS_UG0E_E:
            {
                *addr_cpu16 = ramMap_pst->Ug0e01_u16;
                numValues_u8 = 1;
            }
            break;

            /*****************************************/
            /* voltage ? Ug0a; operation mode WARMUP */
            /*****************************************/
            case RBA_IOEXTCJ135_MEAS_UG0A_E:
            {
                *addr_cpu16 = ramMap_pst->Ug0a01_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ug0iei; operation mode WARMUP */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UG0IEI_E:
            {
                *addr_cpu16 = ramMap_pst->Ug0iei01_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ug0iai; operation mode WARMUP */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UG0IAI_E:
            {
                *addr_cpu16 = ramMap_pst->Ug0iai01_u16;
                numValues_u8 = 1;
            }
            break;

            /******************************************/
            /* voltage ? Ucal; operation mode: WARMUP */
            /******************************************/
            case RBA_IOEXTCJ135_MEAS_UCAL_E:
            {
                *addr_cpu16 = ramMap_pst->Ucal01_u16;
                numValues_u8 = 1;
            }
            break;

            /**************************************************************/
            /* voltage ? Uoff; operation mode: WARMUP                     */
            /* contains depending on OFF bits at MODE register:           */
            /* Uoffgnd1, Uoffgnd2, Uoffgnd3, Uoffvcc1, Uoffvcc2, Uoffvcc3 */
            /**************************************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFGND1_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND1)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFGND2_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND2)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFGND3_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND3)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC1_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC1)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC2_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC2)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC3_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC3)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            /****************************************************/
            /* voltage ? Uref; operation mode: WARMUP           */
            /* contains depending on REF bits at MODE register: */
            /* Uref1, Uref21, Uref22, Uref3                     */
            /****************************************************/
            case RBA_IOEXTCJ135_MEAS_UREF1_E:
            {
                 /* select the correct measurement value by content of bit field REF */

                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF1)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF21_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF21)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF22_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF22)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF3_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF3)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            /*********************************************/
            /* voltage ? Uoffvcc2; operation mode WARMUP */
            /*********************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFVCCI2_E:
            {
                *addr_cpu16 = ramMap_pst->Uoffvcci201_u16;
                numValues_u8 = 1;
            }
            break;

            default:
            {
                /* no value for this measurement mode present set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS,RBA_IOEXTCJ135_E_PARAM_RANGE,idxDev_cu8)
            }
            break;
        } /* end switch(ramIdx_en) */

        /* in case values have been assigned */
        if(numValues_u8 > 0)
        {
            /* check parity of received values */
            rba_IoExtCj135_Expand13BitTo16Bit(addr_cpu16, numValues_u8);
        }
    } /* end of if RAM failure does not exist and
       if ramIdx_en belongs to measurement values (not mode or status words).*/
    else
    {/* Check if ram failure exists*/
        if((stRamFail_b != FALSE ) && (numValues_u8 == 0))
        {/* Ram failure exists and the requested parameter belong to a measurement value*/
            if(ramIdx_en == RBA_IOEXTCJ135_MEAS_UG0IAI_E)
            {
                if (rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].failpos_u8 > RBA_IOEXTCJ135_WRMUP_UG0IAI_POS)
                {
                    /*******************************************/
                    /* voltage ? Ug0iai; operation mode WARMUP */
                    /*******************************************/
                    *addr_cpu16 = ramMap_pst->Ug0iai01_u16;
                    numValues_u8 = 1;
                }
            }
            else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_UG0IEI_E)
            {
                if (rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].failpos_u8 > RBA_IOEXTCJ135_WRMUP_UG0IEI_POS)
                {
                    /*******************************************/
                    /* voltage ? Ug0iei; operation mode WARMUP */
                    /*******************************************/
                    *addr_cpu16 = ramMap_pst->Ug0iei01_u16;
                    numValues_u8 = 1;
                }
            }
            else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_UG0A_E)
            {
                if (rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].failpos_u8 > RBA_IOEXTCJ135_WRMUP_UG0A_POS)
                {
                    /*****************************************/
                    /* voltage ? Ug0a; operation mode WARMUP */
                    /*****************************************/
                    *addr_cpu16 = ramMap_pst->Ug0a01_u16;
                    numValues_u8 = 1;
                }
            }
            else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_UG0E_E)
            {
                if (rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].failpos_u8 > RBA_IOEXTCJ135_WRMUP_UG0E_POS)
                {
                    /*****************************************/
                    /* voltage ? Ug0e; operation mode WARMUP */
                    /*****************************************/
                    *addr_cpu16 = ramMap_pst->Ug0e01_u16;
                    numValues_u8 = 1;
                }
            }
            else
            {
               if(ramIdx_en == RBA_IOEXTCJ135_MEAS_UG0I_E)
               {
                    if (rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].failpos_u8 > RBA_IOEXTCJ135_WRMUP_UG0I_POS)
                    {
                        /*****************************************/
                        /* voltage ? Ug0i; operation mode WARMUP */
                        /*****************************************/
                        *addr_cpu16 = ramMap_pst->Ug0i01_u16;
                        numValues_u8 = 1;
                    }
                }
            } /* end of last else to check if the requested measurement value can be given.*/

            /* in case values have been assigned */
            if(numValues_u8 > 0)
            {
                /* check parity of received values */
                rba_IoExtCj135_Expand13BitTo16Bit(addr_cpu16, numValues_u8);
            }
        } /* end of If(Ram Failure exists)*/
    } /* End of last else. i.e. the requested measurement value does not belong to mode or status
         words. Either a RAM failure exists or an invalid measurement value was asked.*/

    return(numValues_u8);

} /* end of function rba_IoExtCj135_EvalRamSeq_WrmUp */

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    Sub function for evaluation of read RAM sequence at operation mode NORMAL 1 of CJ135.
 * \n The function copies the raw values of the CJ135 RAM into the arrays for the
 *    different measurement values depending on the operation mode of CJ135 device.
 *
 * \param[out]   *addr_cpu16       Pointer to read value buffer
 * \param[in]    ramIdx_en         RAM Value (index) to be read
 * \param[in]    idxDev_cu8        Index of selected device
 * \param[in]    idxEvalRamBuf_cu8 Index of Buffer with readable values
 * \return       uint8             Number of values what have been read
 **********************************************************************************************************************
 */
FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_Normal1( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                   ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                   ,const uint8 idxEvalRamBuf_cu8
                                                                   ,const uint8 idxDev_cu8
                                                                  )
{
    rba_IoExtCj135_RamMapNorm1_tst *ramMap_pst     = NULL_PTR;
    uint16                          optBits_u16    = 0;
    uint16                          offBits_u16    = 0;
    uint16                          refBits_u16    = 0;
    uint16                          uriaBit_u16    = 0;
    uint8                           numValues_u8   = 1;
    uint8                           numIpValues_u8 = 0;
    boolean                         stRamFail_b    = FALSE;

    /* load the address to the read RAM buffer to the temporary variable         */
    /* be aware that the answer of a read command is delayed by 1 transmission ! */
    /* and that at the read RAM sequence at first the MODE register is read for  */
    /* detecting the state of the take data bit (is take data cycle finished ?)  */

    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
       It is ensured that the pointers fit together                 */
    ramMap_pst = (rba_IoExtCj135_RamMapNorm1_tst*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxEvalRamBuf_cu8].rx_au16[1];

    /* get the OPT bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uipe value was measured   */
    /* (Uipe, Uoffipe1, Uoffipe2 and Urie(LN), Uoffvcci1, Uoffvcci2)         */
    optBits_u16 = ((ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_OPT_MSK) >> RBA_IOEXTCJ135_OPT_REG_POS);

    /* get the REF bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uref value was measured (Uref1, Uref21, Uref22, Uref3) */
    refBits_u16 = ((ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_REF_MSK) >> RBA_IOEXTCJ135_REF_REG_POS);

    /* get the OFF bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uoff value was measured   */
    /* (Uoffgnd1, Uoffgnd2, Uoffgnd3, Uoffvcc1, Uoffvcc2, Uoffvcc3)          */
    offBits_u16 = ((ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_OFF_MSK) >> RBA_IOEXTCJ135_OFF_REG_POS);

    /* get the URIA bit from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision whether Uria or Urie(LN) value was measured   */
    uriaBit_u16 = ((ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_URIA_MSK) >> RBA_IOEXTCJ135_URIA_REG_POS);

    /******************************************************************/
    /* MODE register value at RAM address 0; operation mode: NORMAL 1 */
    /******************************************************************/
    if(ramIdx_en == RBA_IOEXTCJ135_MEAS_MODE_E)
    {
        *addr_cpu16 = ramMap_pst->Mode_u16;
    }
    /********************************************************/
    /* Status word 1 value at RAM; operation mode: NORMAL 1 */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD1_E)
    {
        *addr_cpu16 = ramMap_pst->State01_u16;
    }
    /********************************************************/
    /* Status word 2 value at RAM; operation mode: NORMAL 1 */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD2_E)
    {
        *addr_cpu16 = ramMap_pst->State02_u16;
    }
    /********************************************************/
    /* Status word 3 value at RAM; operation mode: NORMAL 1 */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD3_E)
    {
        *addr_cpu16 = ramMap_pst->State03_u16;
    }
    else
    {
        numValues_u8 = 0;
    }

    /*Check if RAM failure exists */
    if(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].stflags_u8
                                   ,RBA_IOEXTCJ135_RAMBNK_STFAILURE
                                  )
      )
    {
        stRamFail_b = TRUE;
    }

    /*Check if RAM failure exists and if ramIdx_en belongs to measurement values (not mode or status words).*/
    if ( (stRamFail_b == FALSE ) && (numValues_u8 == 0))
    {
        /* Other measurement values are accessible only if ram failure is not seen.*/
        /* If the ramIdx_en belongs to the mode or status words , then no need to check for measurement values.*/

        switch(ramIdx_en)
        {
            /***********************************************/
            /* pump current Ip; operation mode: NORMAL 1   */
            /* the values IPOK will also be written here ! */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_IP_E:
            {
                addr_cpu16[0]  = ramMap_pst->Ip01_u16;
                addr_cpu16[1]  = ramMap_pst->Ip02_u16;
                addr_cpu16[2]  = ramMap_pst->Ip03_u16;
                addr_cpu16[3]  = ramMap_pst->Ip04_u16;
                addr_cpu16[4]  = ramMap_pst->Ip05_u16;
                addr_cpu16[5]  = ramMap_pst->Ip06_u16;
                addr_cpu16[6]  = ramMap_pst->Ip07_u16;
                addr_cpu16[7]  = ramMap_pst->Ip08_u16;
                addr_cpu16[8]  = ramMap_pst->Ip09_u16;
                addr_cpu16[9]  = ramMap_pst->Ip10_u16;
                addr_cpu16[10] = ramMap_pst->Ip11_u16;
                addr_cpu16[11] = ramMap_pst->Ip12_u16;
                addr_cpu16[12] = ramMap_pst->Ip13_u16;
                addr_cpu16[13] = ramMap_pst->Ip14_u16;
                addr_cpu16[14] = ramMap_pst->Ip15_u16;

                numIpValues_u8 = 15;

                /* check parity of received values (first pointer) - separates also IPOK bit into variable (second pointer) */
                rba_IoExtCj135_Expand14BitTo16Bit( addr_cpu16,15);
            }
            break;

            /*********************************************/
            /* IPOK flag; operation mode: NORMAL 1 */
            /*********************************************/
            case RBA_IOEXTCJ135_MEAS_IPOK_E:
            {
                /* Clear the variable before doing a bitwise OR operation on it.*/
                *addr_cpu16 = 0;

                /* copy the IPOK flag from the IP value to the return variable */
                *addr_cpu16 |= ( ((ramMap_pst->Ip01_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 0):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip02_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 1):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip03_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 2):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip04_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 3):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip05_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 4):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip06_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 5):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip07_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 6):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip08_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 7):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip09_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 8):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip10_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 9):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip11_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)10):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip12_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)11):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip13_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)12):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip14_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)13):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip15_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)14):(uint16)0 );

                numIpValues_u8 = 1;
            }
            break;

            /*************************************************************/
            /* nernst voltage current less Un0; operation mode: NORMAL 1 */
            /* contains values Uno(LN)                                   */
            /*************************************************************/
            case RBA_IOEXTCJ135_MEAS_UN0_E:
            {
                addr_cpu16[0] = ramMap_pst->Un0Ln01_u16;
                addr_cpu16[1] = ramMap_pst->Un0Ln02_u16;
                addr_cpu16[2] = ramMap_pst->Un0Ln03_u16;
                addr_cpu16[3] = ramMap_pst->Un0Ln04_u16;
                addr_cpu16[4] = ramMap_pst->Un0Ln05_u16;
                numValues_u8 = 5;
            }
            break;

            /*******************************************/
            /* voltage ? Urie operation mode: NORMAL 1 */
            /* contains the values: Urie(LN)           */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_URIE_E:
            {
                /* ATTENTION! Quantity depends on values of mode register (Opt,URIA), therefore index is variable */

                addr_cpu16[0] = ramMap_pst->UrieLn01_u16;
                /* set number of values */
                numValues_u8 = 1;

                if(uriaBit_u16 == 0x00)
                {
                    addr_cpu16[numValues_u8] = ramMap_pst->Uria01UrieLn02_u16;
                    /* increase number of values */
                    numValues_u8 ++;
                }

                if(optBits_u16 == 0x00)
                {
                    addr_cpu16[numValues_u8] = ramMap_pst->UrieLn03Uoffvcci1201_u16;
                    /* increase number of values */
                    numValues_u8 ++;
                }

                addr_cpu16[numValues_u8] = ramMap_pst->UrieLn04_u16;
                /* increase number of values */
                numValues_u8 ++;

                addr_cpu16[numValues_u8] = ramMap_pst->UrieLn05_u16;
                /* increase number of values */
                numValues_u8 ++;
            }
            break;

            /*******************************************/
            /* voltage ? Ugi; operation mode: NORMAL 1 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UGI_E:
            {
                addr_cpu16[0]  = ramMap_pst->Ugi01_u16;
                addr_cpu16[1]  = ramMap_pst->Ugi02_u16;
                addr_cpu16[2]  = ramMap_pst->Ugi03_u16;
                addr_cpu16[3]  = ramMap_pst->Ugi04_u16;
                addr_cpu16[4]  = ramMap_pst->Ugi05_u16;
                numValues_u8 = 5;
            }
            break;

            /*******************************************/
            /* voltage ? UgA; operation mode: NORMAL 1 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UGA_E:
            {
                addr_cpu16[0] = ramMap_pst->Uga01_u16;
                addr_cpu16[1] = ramMap_pst->Uga02_u16;
                addr_cpu16[2] = ramMap_pst->Uga03_u16;
                addr_cpu16[3] = ramMap_pst->Uga04_u16;
                addr_cpu16[4] = ramMap_pst->Uga05_u16;
                numValues_u8 = 5;
            }
            break;

            /*******************************************/
            /* voltage ? Ug0; operation mode: NORMAL 1 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UG0_E:
            {
                *addr_cpu16 = ramMap_pst->Ug001_u16;
                numValues_u8 = 1;
            }
            break;

            /********************************************/
            /* voltage ? Uria; operation mode: NORMAL 1 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_URIA_E:
            {
                if(uriaBit_u16 == 0x01)
                {
                    numValues_u8 = 1;
                    *addr_cpu16 = ramMap_pst->Uria01UrieLn02_u16;
                }
            }
            break;

            /********************************************/
            /* voltage ? Uape; operation mode: NORMAL 1 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UAPE_E:
            {
                numValues_u8 = 1;
                *addr_cpu16 = ramMap_pst->Uape01_u16;
            }
            break;

            /************************************************/
            /* voltage ? Uipe; operation mode: NORMAL 1     */
            /* voltage ? Uoffipe1; operation mode: NORMAL 1 */
            /* voltage ? Uoffipe2; operation mode: NORMAL 1 */
            /************************************************/
            case RBA_IOEXTCJ135_MEAS_UIPE_E:
            {
                /* select the correct measurement value by content of bit field REF */
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UIPE_VAL)
                {
                    *addr_cpu16 = ramMap_pst->Uipe01Uoffipe1201_u16;
                    numValues_u8 = 1;
                } /* end if condition - optBits_u16 */
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFIPE1_E:
            {
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFIPE1_VAL)
                {
                    *addr_cpu16 = ramMap_pst->Uipe01Uoffipe1201_u16;
                    numValues_u8 = 1;
                } /* end if condition - optBits_u16 */
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFIPE2_E:
            {
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFIPE2_VAL)
                {
                    *addr_cpu16 = ramMap_pst->Uipe01Uoffipe1201_u16;
                    numValues_u8 = 1;
                } /* end if condition - optBits_u16 */
            }
            break;

            /******************************************/
            /* voltage ? Up; operation mode: NORMAL 1 */
            /* contains values Up(LP)                 */
            /******************************************/
            case RBA_IOEXTCJ135_MEAS_UP_E:
            {
                *addr_cpu16 = ramMap_pst->UpLp01_u16;
                numValues_u8 = 1;
            }
            break;

            /***********************************************************/
            /* pump voltage current less Up0; operation mode: NORMAL 1 */
            /* contains both types: Up0(LP) and Up0r(n)                */
            /***********************************************************/
            case RBA_IOEXTCJ135_MEAS_UP0_E:
            {
                addr_cpu16[0]   = ramMap_pst->Up0Lp01_u16;
                addr_cpu16[1]   = ramMap_pst->Up0Lp02_u16;
                addr_cpu16[2]   = ramMap_pst->Up0Rn01_u16;
                addr_cpu16[3]   = ramMap_pst->Up0Lp03_u16;
                addr_cpu16[4]   = ramMap_pst->Up0Rn02_u16;
                addr_cpu16[5]   = ramMap_pst->Up0Rn03_u16;
                addr_cpu16[6]   = ramMap_pst->Up0Lp04_u16;
                addr_cpu16[7]   = ramMap_pst->Up0Lp05_u16;
                addr_cpu16[8]   = ramMap_pst->Up0Rn04_u16;
                addr_cpu16[9]   = ramMap_pst->Up0Lp06_u16;
                addr_cpu16[10]  = ramMap_pst->Up0Lp07_u16;
                addr_cpu16[11]  = ramMap_pst->Up0Rn05_u16;
                addr_cpu16[12]  = ramMap_pst->Up0Lp08_u16;
                addr_cpu16[13]  = ramMap_pst->Up0Lp09_u16;
                addr_cpu16[14]  = ramMap_pst->Up0Rn06_u16;
                numValues_u8 = 15;
            }
            break;

            /*************************************************/
            /* voltage ? Uoffvcci1; operation mode: NORMAL 1 */
            /* voltage ? Uoffvcci2; operation mode: NORMAL 1 */
            /*************************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFVCCI1_E:
            {
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFVCCI1_VAL)
                {
                    *addr_cpu16 = ramMap_pst->UrieLn03Uoffvcci1201_u16;
                    numValues_u8 = 1;
                }/* end if condition - optBits_u16 */
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCCI2_E:
            {
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFVCCI2_VAL)
                {
                    *addr_cpu16 = ramMap_pst->UrieLn03Uoffvcci1201_u16;
                    numValues_u8 = 1;
                } /* end if condition - optBits_u16 */
            }
            break;

            /********************************************/
            /* voltage ? Ucal; operation mode: NORMAL 1 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UCAL_E:
            {
                *addr_cpu16 = ramMap_pst->Ucal01_u16;
                numValues_u8 = 1;
            }
            break;

            /**************************************************************/
            /* voltage ? Uoff; operation mode: NORMAL 1                   */
            /* contains depending on OFF bits at MODE register:           */
            /* Uoffgnd1, Uoffgnd2, Uoffgnd3, Uoffvcc1, Uoffvcc2, Uoffvcc3 */
            /**************************************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFGND1_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND1)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFGND2_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND2)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFGND3_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND3)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC1_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC1)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC2_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC2)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC3_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC3)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            /****************************************************/
            /* voltage ? Uref; operation mode: NORMAL 1         */
            /* contains depending on REF bits at MODE register: */
            /* Uref1, Uref21, Uref22, Uref3                     */
            /****************************************************/
            case RBA_IOEXTCJ135_MEAS_UREF1_E:
            {
                /* select the correct measurement value by content of bit field REF */
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF1)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF21_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF21)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF22_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF22)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF3_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF3)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;
            default:
            {
                /* no value for this measurement mode present set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS,RBA_IOEXTCJ135_E_PARAM_RANGE,idxDev_cu8)
            }
            break;
        } /* end of switch(ramIdx_en) */

        /* in case values have been assigned */
        if(numValues_u8 > 0)
        {
            /* check parity of received values */
            rba_IoExtCj135_Expand13BitTo16Bit(addr_cpu16, numValues_u8);
        }
        else /* probably a IP value was read */
        {
            numValues_u8 = numIpValues_u8;
        }

    } /*end of if RAM failure does not exist and
       if ramIdx_en belongs to measurement values (not mode or status words).*/

    return(numValues_u8);
}   /* end of function rba_IoExtCj135_EvalRamSeq_Normal1 */
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    Sub function for evaluation of read RAM sequence at operation mode NORMAL 2 of CJ135.
 * \n The function copies the raw values of the CJ135 RAM into the arrays for the
 *    different measurement values depending on the operation mode of CJ135 device.
 *
 * \param[out]   *addr_cpu16       Pointer to read value buffer
 * \param[in]    ramIdx_en         RAM Value (index) to be read
 * \param[in]    idxDev_cu8        Index of selected device
 * \param[in]    idxEvalRamBuf_cu8 Index of Buffer with readable values
 * \return       uint8             Number of values what have been read
 **********************************************************************************************************************
 */
FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_Normal2( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                   ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                   ,const uint8 idxEvalRamBuf_cu8
                                                                   ,const uint8 idxDev_cu8
                                                                  )
{
    rba_IoExtCj135_RamMapNorm2_tst *ramMap_pst     = NULL_PTR;
    uint16                          offBits_u16    = 0;
    uint16                          refBits_u16    = 0;
    uint8                           numValues_u8   = 1;
    uint8                           numIpValues_u8 = 0;
    boolean                         stRamFail_b    = FALSE;

    /* load the address to the read RAM buffer to the temporary variable         */
    /* be aware that the answer of a read command is delayed by 1 transmission ! */
    /* and that at the read RAM sequence at first the MODE register is read for  */
    /* detecting the state of the take data bit (is take data cycle finished ?)  */
    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
       It is ensured that the pointers fit together   */
    ramMap_pst = (rba_IoExtCj135_RamMapNorm2_tst*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxEvalRamBuf_cu8].rx_au16[1];

    /* get the REF bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uref value was measured (Uref1, Uref21, Uref22, Uref3) */
    refBits_u16 = ( (ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_REF_MSK) >> RBA_IOEXTCJ135_REF_REG_POS);

    /* get the OFF bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uoff value was measured     */
    /* (Uoffgnd1, Uoffgnd2, Uoffgnd3, Uoffvcc1, Uoffvcc2, Uoffvcc3)           */
    offBits_u16 = ( (ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_OFF_MSK) >> RBA_IOEXTCJ135_OFF_REG_POS);

    /******************************************************************/
    /* MODE register value at RAM address 0; operation mode: NORMAL 2 */
    /******************************************************************/
    if(ramIdx_en == RBA_IOEXTCJ135_MEAS_MODE_E)
    {
        *addr_cpu16 = ramMap_pst->Mode_u16;
    }
    /********************************************************/
    /* Status word 1 value at RAM; operation mode: NORMAL 2 */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD1_E)
    {
        *addr_cpu16 = ramMap_pst->State01_u16;
    }
    /********************************************************/
    /* Status word 2 value at RAM; operation mode: NORMAL 2 */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD2_E)
    {
        *addr_cpu16 = ramMap_pst->State02_u16;
    }
    /********************************************************/
    /* Status word 3 value at RAM; operation mode: NORMAL 2 */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD3_E)
    {
        *addr_cpu16 = ramMap_pst->State03_u16;
    }
    else
    {
        numValues_u8 = 0;
    }

    /*Check if RAM failure exists */
    if(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].stflags_u8
                                   ,RBA_IOEXTCJ135_RAMBNK_STFAILURE
                                  )
      )
    {
        stRamFail_b = TRUE;
    }

    /*Check if RAM failure exists and if ramIdx_en belongs to measurement values (not mode or status words).*/
    if ( (stRamFail_b == FALSE ) && (numValues_u8 == 0))
    {/* Other measurement values are accessible only if ram failure is not seen.*/
     /* If the ramIdx_en belongs to the mode or status words , then no need to check for measurement
        values.*/
        switch(ramIdx_en)
        {
            /***********************************************/
            /* pump current Ip; operation mode: NORMAL 2   */
            /* the values IPOK will also be written here ! */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_IP_E:
            {
                addr_cpu16[0]  = ramMap_pst->Ip01_u16;
                addr_cpu16[1]  = ramMap_pst->Ip02_u16;
                addr_cpu16[2]  = ramMap_pst->Ip03_u16;
                addr_cpu16[3]  = ramMap_pst->Ip04_u16;
                addr_cpu16[4]  = ramMap_pst->Ip05_u16;
                addr_cpu16[5]  = ramMap_pst->Ip06_u16;
                addr_cpu16[6]  = ramMap_pst->Ip07_u16;
                addr_cpu16[7]  = ramMap_pst->Ip08_u16;
                addr_cpu16[8]  = ramMap_pst->Ip09_u16;
                addr_cpu16[9]  = ramMap_pst->Ip10_u16;
                addr_cpu16[10] = ramMap_pst->Ip11_u16;
                addr_cpu16[11] = ramMap_pst->Ip12_u16;
                addr_cpu16[12] = ramMap_pst->Ip13_u16;
                addr_cpu16[13] = ramMap_pst->Ip14_u16;
                addr_cpu16[14] = ramMap_pst->Ip15_u16;

                numIpValues_u8 = 15;

                /* check parity of received values (first pointer)
                   - separates also IPOK bit into variable (second pointer) */
                rba_IoExtCj135_Expand14BitTo16Bit( addr_cpu16,15);
            }
            break;

            /*********************************************/
            /* IPOK flag; operation mode: NORMAL 2 */
            /*********************************************/
            case RBA_IOEXTCJ135_MEAS_IPOK_E:
            {
                /* Clear the variable before doing a bitwise OR operation on it.*/
                *addr_cpu16 = 0;

                /* copy the IPOK flag from the IP value to the return variable */
                *addr_cpu16 |= ( ((ramMap_pst->Ip01_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 0):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip02_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 1):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip03_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 2):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip04_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 3):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip05_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 4):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip06_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 5):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip07_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 6):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip08_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 7):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip09_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 8):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip10_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 9):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip11_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)10):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip12_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)11):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip13_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)12):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip14_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)13):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip15_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)14):(uint16)0 );

                numIpValues_u8 = 1;
            }
            break;

            /***********************************************************/
            /* pump voltage current less Up0; operation mode: NORMAL 2 */
            /* contains both types: Up0(LP) and Up0r(n)                */
            /***********************************************************/
            case RBA_IOEXTCJ135_MEAS_UP0_E:
            {
                addr_cpu16[0]  = ramMap_pst->Up0Lp01_u16;
                addr_cpu16[1]  = ramMap_pst->Up0Lp02_u16;
                addr_cpu16[2]  = ramMap_pst->Up0Rn01_u16;
                addr_cpu16[3]  = ramMap_pst->Up0Rn02_u16;
                addr_cpu16[4]  = ramMap_pst->Up0Lp03_u16;
                addr_cpu16[5]  = ramMap_pst->Up0Lp04_u16;
                addr_cpu16[6]  = ramMap_pst->Up0Lp05_u16;
                addr_cpu16[7]  = ramMap_pst->Up0Lp06_u16;
                addr_cpu16[8]  = ramMap_pst->Up0Lp07_u16;
                addr_cpu16[9]  = ramMap_pst->Up0Lp08_u16;
                addr_cpu16[10] = ramMap_pst->Up0Lp09_u16;
                addr_cpu16[11] = ramMap_pst->Up0Lp10_u16;
                addr_cpu16[12] = ramMap_pst->Up0Lp11_u16;
                addr_cpu16[13] = ramMap_pst->Up0Lp12_u16;
                addr_cpu16[14] = ramMap_pst->Up0Lp13_u16;
                numValues_u8 = 15;
            }
            break;

            /*************************************************************/
            /* nernst voltage current less Un0; operation mode: NORMAL 2 */
            /* contains the values Un0(LN)                               */
            /*************************************************************/
            case RBA_IOEXTCJ135_MEAS_UN0_E:
            {
                *addr_cpu16 = ramMap_pst->Un0Ln01_u16;
                numValues_u8 = 1;
            }
            break;

            /**********************************************/
            /* voltage ? Urie; operation mode: NORMAL 2 */
            /* contains value: Urie(LN)                 */
            /**********************************************/
            case RBA_IOEXTCJ135_MEAS_URIE_E:
            {
                *addr_cpu16 = ramMap_pst->UrieLn01_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ug0; operation mode: NORMAL 2 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UG0_E:
            {
                *addr_cpu16 = ramMap_pst->Ug001_u16;
                numValues_u8 = 1;
            }
            break;

            /********************************************/
            /* voltage ? Ugui; operation mode: NORMAL 2 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UGUI_E:
            {
                addr_cpu16[0]  =  ramMap_pst->Ugui01_u16;
                addr_cpu16[1]  =  ramMap_pst->Ugui02_u16;
                addr_cpu16[2]  =  ramMap_pst->Ugui03_u16;
                addr_cpu16[3]  =  ramMap_pst->Ugui04_u16;
                addr_cpu16[4]  =  ramMap_pst->Ugui05_u16;
                addr_cpu16[5]  =  ramMap_pst->Ugui06_u16;
                addr_cpu16[6]  =  ramMap_pst->Ugui07_u16;
                addr_cpu16[7]  =  ramMap_pst->Ugui08_u16;
                addr_cpu16[8]  =  ramMap_pst->Ugui09_u16;
                addr_cpu16[9]  =  ramMap_pst->Ugui10_u16;
                addr_cpu16[10] =  ramMap_pst->Ugui11_u16;
                numValues_u8 = 11;
            }
            break;

            /********************************************/
            /* voltage ? Ucal; operation mode: NORMAL 2 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UCAL_E:
            {
                *addr_cpu16 = ramMap_pst->Ucal01_u16;
                numValues_u8 = 1;
            }
            break;

            /**************************************************************/
            /* voltage ? Uoff; operation mode: NORMAL 2                   */
            /* contains depending on OFF bits at MODE register:           */
            /* Uoffgnd1, Uoffgnd2, Uoffgnd3, Uoffvcc1, Uoffvcc2, Uoffvcc3 */
            /**************************************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFGND1_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND1)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFGND2_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND2)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFGND3_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND3)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC1_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC1)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC2_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC2)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC3_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC3)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            /****************************************************/
            /* voltage ? Uref; operation mode: NORMAL 2         */
            /* contains depending on REF bits at MODE register: */
            /* Uref1, Uref21, Uref22, Uref3                     */
            /****************************************************/
            case RBA_IOEXTCJ135_MEAS_UREF1_E:
            {
                /* select the correct measurement value by content of bit field REF */
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF1)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF21_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF21)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF22_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF22)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF3_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF3)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            /******************************************/
            /* voltage ? Up; operation mode: NORMAL 2 */
            /* contains values Up(LP)                 */
            /******************************************/
            case RBA_IOEXTCJ135_MEAS_UP_E:
            {
                *addr_cpu16 = ramMap_pst->UpLp01_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Uga; operation mode: NORMAL 2 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UGA_E:
            {
                *addr_cpu16 = ramMap_pst->Uga01_u16;
                numValues_u8 = 1;
            }
            break;

            /********************************************/
            /* voltage ? Ugua; operation mode: NORMAL 2 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UGUA_E:
            {
                addr_cpu16[0]  =   ramMap_pst->Ugua01_u16;
                addr_cpu16[1]  =   ramMap_pst->Ugua02_u16;
                addr_cpu16[2]  =   ramMap_pst->Ugua03_u16;
                addr_cpu16[3]  =   ramMap_pst->Ugua04_u16;
                addr_cpu16[4]  =   ramMap_pst->Ugua05_u16;
                addr_cpu16[5]  =   ramMap_pst->Ugua06_u16;
                addr_cpu16[6]  =   ramMap_pst->Ugua07_u16;
                addr_cpu16[7]  =   ramMap_pst->Ugua08_u16;
                addr_cpu16[8]  =   ramMap_pst->Ugua09_u16;
                addr_cpu16[9]  =   ramMap_pst->Ugua10_u16;
                addr_cpu16[10] =   ramMap_pst->Ugua11_u16;
                numValues_u8 = 11;
            }
            break;

            default:
            {
                /* no value for this measurement mode present set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS,RBA_IOEXTCJ135_E_PARAM_RANGE,idxDev_cu8)
            }
            break;
        } /* end switch(ramIdx_en) */

        /* in case values have been assigned */
        if(numValues_u8 > 0)
        {
            /* check parity of received values */
            rba_IoExtCj135_Expand13BitTo16Bit(addr_cpu16, numValues_u8);
        }
        else /* probably a IP value was read */
        {
            numValues_u8 = numIpValues_u8;
        }

    } /*end of if RAM failure does not exist and
       if ramIdx_en belongs to measurement values (not mode or status words).*/

    return(numValues_u8);
} /* end of function rba_IoExtCj135_EvalRamSeq_Normal2 */
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    Sub function for evaluation of read RAM sequence at operation mode NORMAL 3 of CJ135.
 * \n The function copies the raw values of the CJ135 RAM into the arrays for the
 *    different measurement values depending on the operation mode of CJ135 device.
 *
 * \param[out]   *addr_cpu16       Pointer to read value buffer
 * \param[in]    ramIdx_en         RAM Value (index) to be read
 * \param[in]    idxDev_cu8        Index of selected device
 * \param[in]    idxEvalRamBuf_cu8 Index of Buffer with readable values
 * \return       uint8             Number of values what have been read
 **********************************************************************************************************************
 */
FUNC(uint8, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRamMeas_Normal3( CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                   ,const rba_IoExtCj135_MeasVal_ten ramIdx_en
                                                                   ,const uint8 idxEvalRamBuf_cu8
                                                                   ,const uint8 idxDev_cu8
                                                                  )
{
    rba_IoExtCj135_RamMapNorm3_tst *ramMap_pst     = NULL_PTR;
    uint16                          uriaBit_u16    = 0;
    uint16                          optBits_u16    = 0;
    uint16                          offBits_u16    = 0;
    uint16                          refBits_u16    = 0;
    uint8                           numValues_u8   = 1;
    uint8                           numIpValues_u8 = 0;
    boolean                         stRamFail_b    = FALSE;

    /* load the address to the read RAM buffer to the temporary variable         */
    /* be aware that the answer of a read command is delayed by 1 transmission ! */
    /* and that at the read RAM sequence at first the MODE register is read for  */
    /* detecting the state of the take data bit (is take data cycle finished ?)  */
    /* MR12 RULE 11.3 VIOLATION: Casting to different object pointer type.
       It is ensured that the pointers fit together   */
    ramMap_pst = (rba_IoExtCj135_RamMapNorm3_tst*)&rba_IoExtCj135_RamBnk_cas[idxDev_cu8][idxEvalRamBuf_cu8].rx_au16[1];

    /* get the OPT bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uipe value was measured     */
    /* (Uipe, Uoffipe1, Uoffipe2 and Urie(LN), Uoffvcci1, Uoffvcci2)          */
    optBits_u16 = ( (ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_OPT_MSK) >> RBA_IOEXTCJ135_OPT_REG_POS);

    /* get the REF bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uref value was measured (Uref1, Uref21, Uref22, Uref3) */
    refBits_u16 = ( (ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_REF_MSK) >> RBA_IOEXTCJ135_REF_REG_POS);

    /* get the OFF bit field from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision which Uoff value was measured   */
    /* (Uoffgnd1, Uoffgnd2, Uoffgnd3, Uoffvcc1, Uoffvcc2, Uoffvcc3)          */
    offBits_u16 = ( (ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_OFF_MSK) >> RBA_IOEXTCJ135_OFF_REG_POS);

    /* get the URIA bit from the MODE register found at RAM address 0x00 */
    /* this will be used later for decision whether Uria or Urie(LN) value was measured   */
    uriaBit_u16 = ( (ramMap_pst->Mode_u16 & RBA_IOEXTCJ135_URIA_MSK) >> RBA_IOEXTCJ135_URIA_REG_POS);


    /******************************************************************/
    /* MODE register value at RAM address 0; operation mode: NORMAL 3 */
    /******************************************************************/
    if(ramIdx_en == RBA_IOEXTCJ135_MEAS_MODE_E)
    {
        *addr_cpu16 = ramMap_pst->Mode_u16;
    }
    /********************************************************/
    /* Status word 1 value at RAM; operation mode: NORMAL 3 */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD1_E)
    {
        *addr_cpu16 = ramMap_pst->State01_u16;
    }
    /********************************************************/
    /* Status word 2 value at RAM; operation mode: NORMAL 3 */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD2_E)
    {
        *addr_cpu16 = ramMap_pst->State02_u16;
    }
    /********************************************************/
    /* Status word 3 value at RAM; operation mode: NORMAL 3 */
    /********************************************************/
    else if(ramIdx_en == RBA_IOEXTCJ135_MEAS_STWRD3_E)
    {
        *addr_cpu16 = ramMap_pst->State03_u16;
    }
    else
    {
        numValues_u8 = 0;
    }

    /*Check if RAM failure exists */
    if(rba_IoExtCj135_TstBitSet_u8( rba_IoExtCj135_RamMeas_Info_ast[idxDev_cu8][idxEvalRamBuf_cu8].stflags_u8
                                   ,RBA_IOEXTCJ135_RAMBNK_STFAILURE
                                  )
      )
    {
        stRamFail_b = TRUE;
    }
    /*Check if RAM failure exists and if ramIdx_en belongs to measurement values (not mode or status words).*/

    if ( (stRamFail_b == FALSE ) && (numValues_u8 == 0))
    {
        /* Other measurement values are accessible only if ram failure is not seen.*/
        /* If the ramIdx_en belongs to the mode or status words , then no need to check for measurement values.*/

        switch(ramIdx_en)
        {
            /***********************************************/
            /* pump current Ip; operation mode: NORMAL 3   */
            /* the values IPOK will also be written here ! */
            /***********************************************/
            case RBA_IOEXTCJ135_MEAS_IP_E:
            {
                addr_cpu16[0]  = ramMap_pst->Ip01_u16;
                addr_cpu16[1]  = ramMap_pst->Ip02_u16;
                addr_cpu16[2]  = ramMap_pst->Ip03_u16;
                addr_cpu16[3]  = ramMap_pst->Ip04_u16;
                addr_cpu16[4]  = ramMap_pst->Ip05_u16;
                addr_cpu16[5]  = ramMap_pst->Ip06_u16;
                addr_cpu16[6]  = ramMap_pst->Ip07_u16;
                addr_cpu16[7]  = ramMap_pst->Ip08_u16;
                addr_cpu16[8]  = ramMap_pst->Ip09_u16;
                addr_cpu16[9]  = ramMap_pst->Ip10_u16;
                addr_cpu16[10] = ramMap_pst->Ip11_u16;
                addr_cpu16[11] = ramMap_pst->Ip12_u16;
                addr_cpu16[12] = ramMap_pst->Ip13_u16;
                addr_cpu16[13] = ramMap_pst->Ip14_u16;
                addr_cpu16[14] = ramMap_pst->Ip15_u16;

                numIpValues_u8 = 15;

                /* check parity of received values (first pointer)
                   - separates also IPOK bit into variable (second pointer) */
                rba_IoExtCj135_Expand14BitTo16Bit( addr_cpu16,15);
            }
            break;

            /*********************************************/
            /* IPOK flag; operation mode: NORMAL 3       */
            /*********************************************/
            case RBA_IOEXTCJ135_MEAS_IPOK_E:
            {
                /* Clear the variable before doing a bitwise OR operation on it.*/
                *addr_cpu16 = 0;

                /* copy the IPOK flag from the IP value to the return variable */
                *addr_cpu16 |= ( ((ramMap_pst->Ip01_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 0):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip02_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 1):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip03_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 2):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip04_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 3):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip05_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 4):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip06_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 5):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip07_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 6):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip08_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 7):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip09_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 8):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip10_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16) 9):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip11_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)10):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip12_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)11):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip13_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)12):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip14_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)13):(uint16)0 );
                *addr_cpu16 |= ( ((ramMap_pst->Ip15_u16 & (uint16)0x02) != (uint16)0) ? (uint16)((uint16)1<<(uint16)14):(uint16)0 );

                numIpValues_u8 = 1;
            }
            break;

            /***********************************************************/
            /* pump voltage current less Up0; operation mode: NORMAL 3 */
            /***********************************************************/
            case RBA_IOEXTCJ135_MEAS_UP0_E:
            {
                addr_cpu16[0]  = ramMap_pst->Up0Lp01_u16;
                addr_cpu16[1]  = ramMap_pst->Up0Lp02_u16;
                addr_cpu16[2]  = ramMap_pst->Up0Lp03_u16;
                addr_cpu16[3]  = ramMap_pst->Up0Lp04_u16;
                addr_cpu16[4]  = ramMap_pst->Up0Lp05_u16;
                numValues_u8 = 5;
            }
            break;

            /*******************************************/
            /* voltage ? Ui21 operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UI21_E:
            {
                addr_cpu16[0] = ramMap_pst->Ui2101_u16;
                addr_cpu16[1] = ramMap_pst->Ui2102_u16;
                addr_cpu16[2] = ramMap_pst->Ui2103_u16;
                addr_cpu16[3] = ramMap_pst->Ui2104_u16;
                addr_cpu16[4] = ramMap_pst->Ui2105_u16;
                numValues_u8 = 5;
            }
            break;

            /******************************************/
            /* voltage ? Ua2 operation mode: NORMAL 3 */
            /******************************************/
            case RBA_IOEXTCJ135_MEAS_UA2_E:
            {
                addr_cpu16[0] = ramMap_pst->Ua201_u16;
                addr_cpu16[1] = ramMap_pst->Ua202_u16;
                addr_cpu16[2] = ramMap_pst->Ua203_u16;
                addr_cpu16[3] = ramMap_pst->Ua204_u16;
                addr_cpu16[4] = ramMap_pst->Ua205_u16;
                numValues_u8 = 5;
            }
            break;

            /******************************************/
            /* voltage ? Up; operation mode: NORMAL 3 */
            /* contains values Up(LP)                 */
            /******************************************/
            case RBA_IOEXTCJ135_MEAS_UP_E:
            {
                addr_cpu16[0] = ramMap_pst->UpLp01_u16;
                addr_cpu16[1] = ramMap_pst->UpLp02_u16;
                addr_cpu16[2] = ramMap_pst->UpLp03_u16;
                addr_cpu16[3] = ramMap_pst->UpLp04_u16;
                addr_cpu16[4] = ramMap_pst->UpLp05_u16;
                numValues_u8 = 5;
            }
            break;

            /*************************************************************/
            /* nernst voltage current less Un0; operation mode: NORMAL 3 */
            /* contains the values Un0(LN)                               */
            /*************************************************************/
            case RBA_IOEXTCJ135_MEAS_UN0_E:
            {
                addr_cpu16[0] = ramMap_pst->Un0Ln01_u16;
                addr_cpu16[1] = ramMap_pst->Un0Ln02_u16;
                addr_cpu16[2] = ramMap_pst->Un0Ln03_u16;
                addr_cpu16[3] = ramMap_pst->Un0Ln04_u16;
                addr_cpu16[4] = ramMap_pst->Un0Ln05_u16;
                numValues_u8 = 5;
            }
            break;

            /*******************************************/
            /* voltage ? Urie operation mode: NORMAL 3 */
            /* contains the values: Urie(LN)           */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_URIE_E:
            {
                /* ATTENTION! Quantity depends on values of mode register (Opt,URIA), therefore index is variable */

                addr_cpu16[0] = ramMap_pst->UrieLn01_u16;
                /* set number of values */
                numValues_u8 = 1;

                if(uriaBit_u16 == 0x00)
                {
                    addr_cpu16[numValues_u8] = ramMap_pst->Uria01UrieLn02_u16;
                    /* increase number of values */
                    numValues_u8 ++;
                }

                if(optBits_u16 == 0x00)
                {
                    addr_cpu16[numValues_u8] = ramMap_pst->UrieLn03Uoffvcci1201_u16;
                    /* increase number of values */
                    numValues_u8 ++;
                }

                addr_cpu16[numValues_u8] = ramMap_pst->UrieLn04_u16;
                /* increase number of values */
                numValues_u8 ++;

                addr_cpu16[numValues_u8] = ramMap_pst->UrieLn05_u16;
                /* increase number of values */
                numValues_u8 ++;
            }
            break;

            /*******************************************/
            /* voltage ? Ug0; operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UG0_E:
            {
                *addr_cpu16 = ramMap_pst->Ug001_u16;
                numValues_u8 = 1;
            }
            break;

            /********************************************/
            /* voltage ? Uria; operation mode: NORMAL 3 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_URIA_E:
            {
                if(uriaBit_u16 == 0x01)
                {
                    *addr_cpu16 = ramMap_pst->Uria01UrieLn02_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            /*************************************************/
            /* voltage ? Uoffvcci1; operation mode: NORMAL 3 */
            /* voltage ? Uoffvcci2; operation mode: NORMAL 3 */
            /*************************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFVCCI1_E:
            {
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFVCCI1_VAL)
                {
                    *addr_cpu16 = ramMap_pst->UrieLn03Uoffvcci1201_u16;
                    numValues_u8 = 1;
                }/* end if condition - optBits_u16 */
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCCI2_E:
            {
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFVCCI2_VAL)
                {
                    *addr_cpu16 = ramMap_pst->UrieLn03Uoffvcci1201_u16;
                    numValues_u8 = 1;
                } /* end if condition - optBits_u16 */
            }
            break;

            /*******************************************/
            /* voltage ? Ugi; operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UGI_E:
            {
                *addr_cpu16 = ramMap_pst->Ugi01Uga01_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Uga; operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UGA_E:
            {
                *addr_cpu16 = ramMap_pst->Uga02Ugi02_u16;
                numValues_u8 = 1;
            }
            break;

            /********************************************/
            /* voltage ? Ucal; operation mode: NORMAL 3 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UCAL_E:
            {
                *addr_cpu16 = ramMap_pst->Ucal01_u16;
                numValues_u8 = 1;
            }
            break;

            /**************************************************************/
            /* voltage ? Uoff; operation mode: NORMAL 3                   */
            /* contains depending on OFF bits at MODE register:           */
            /* Uoffgnd1, Uoffgnd2, Uoffgnd3, Uoffvcc1, Uoffvcc2, Uoffvcc3 */
            /**************************************************************/
            case RBA_IOEXTCJ135_MEAS_UOFFGND1_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND1)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFGND2_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND2)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFGND3_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFGND3)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC1_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC1)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC2_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC2)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFVCC3_E:
            {
                if(offBits_u16 == RBA_IOEXTCJ135_OFF_UOFFVCC3)
                {
                    *addr_cpu16 = ramMap_pst->Uoff01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            /****************************************************/
            /* voltage ? Uref; operation mode: NORMAL 3         */
            /* contains depending on REF bits at MODE register: */
            /* Uref1, Uref21, Uref22, Uref3                     */
            /****************************************************/
            case RBA_IOEXTCJ135_MEAS_UREF1_E:
            {
                /* select the correct measurement value by content of bit field REF */
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF1)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF21_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF21)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF22_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF22)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UREF3_E:
            {
                if(refBits_u16 == RBA_IOEXTCJ135_REF_UREF3)
                {
                    *addr_cpu16 = ramMap_pst->Uref01_u16;
                    numValues_u8 = 1;
                }
            }
            break;
            /********************************************/
            /* voltage ? Ugui; operation mode: NORMAL 3 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UGUI_E:
            {
                *addr_cpu16 =  ramMap_pst->Ugui01Ugua01_u16;
                numValues_u8 = 1;
            }
            break;

            /********************************************/
            /* voltage ? Ugua; operation mode: NORMAL 3 */
            /********************************************/
            case RBA_IOEXTCJ135_MEAS_UGUA_E:
            {
                *addr_cpu16 =   ramMap_pst->Ugua01Ugui01_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ua31 operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UA31_E:
            {
                *addr_cpu16 = ramMap_pst->Ua3101_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ua32 operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UA32_E:
            {
                *addr_cpu16 = ramMap_pst->Ua3201_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ua33 operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UA33_E:
            {
                *addr_cpu16 = ramMap_pst->Ua3301_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ui22 operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UI22_E:
            {
                *addr_cpu16 = ramMap_pst->Ui2201_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ui23 operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UI23_E:
            {
                *addr_cpu16 = ramMap_pst->Ui2301_u16;
                numValues_u8 = 1;
            }
            break;

            /*******************************************/
            /* voltage ? Ui24 operation mode: NORMAL 3 */
            /*******************************************/
            case RBA_IOEXTCJ135_MEAS_UI24_E:
            {
                *addr_cpu16 = ramMap_pst->Ui2401_u16;
                numValues_u8 = 1;
            }
            break;

            /************************************************/
            /* voltage ? Ui4 operation mode: NORMAL 3       */
            /* voltage ? Uoffipe1; operation mode: NORMAL 3 */
            /* voltage ? Uoffipe2; operation mode: NORMAL 3 */
            /************************************************/
            case RBA_IOEXTCJ135_MEAS_UI4_E:
            {
                /* select the correct measurement value by content of bit field REF */
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UI4_VAL)
                {
                    *addr_cpu16 = ramMap_pst->Ui401Uoffipe1201_u16;
                    numValues_u8 = 1;
                } /* end if condition - optBits_u16 */
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFIPE1_E:
            {
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFIPE1_VAL)
                {
                    *addr_cpu16 = ramMap_pst->Ui401Uoffipe1201_u16;
                    numValues_u8 = 1;
                } /* end if condition - optBits_u16 */
            }
            break;

            case RBA_IOEXTCJ135_MEAS_UOFFIPE2_E:
            {
                if(optBits_u16 == RBA_IOEXTCJ135_OPT_UOFFIPE2_VAL)
                {
                    *addr_cpu16 = ramMap_pst->Ui401Uoffipe1201_u16;
                    numValues_u8 = 1;
                } /* end if condition - optBits_u16 */
            }
            break;

            default:
            {
                /* no value for this measurement mode present set DET error */
                RBA_IOEXTCJ135_DET_REPORTERROR(RBA_IOEXTCJ135_APP_ID_GET_RAMMEAS,RBA_IOEXTCJ135_E_PARAM_RANGE,idxDev_cu8)
            }
            break;
        } /* end of switch(ramIdx_en) */

        /* in case values have been assigned */
        if(numValues_u8 > 0)
        {
            /* check parity of received values */
            rba_IoExtCj135_Expand13BitTo16Bit(addr_cpu16, numValues_u8);
        }
        else /* probably a IP value was read */
        {
            numValues_u8 = numIpValues_u8;
        }
    } /* end of if RAM failure does not exist and
         if ramIdx_en belongs to measurement values (not mode or status words).*/
    return(numValues_u8);
} /* end of function rba_IoExtCj135_EvalRamSeq_Normal3 */
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    Helper function for expanding several 13 bit measurement values to 16 bit with
 *    with respect to the original sign.
 * \n The parity bit (bit 0) is shifted out of the measurement values.
 *
 * This function will only work for 13 bit measurement values !!!
 *
 * \param[out]   *val_cpu16        Pointer to the measurement values
 * \param[in]    numVal_cu8        Number of measurement values which must be checked
 * \return     - none
 **********************************************************************************************************************
 */
static FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Expand13BitTo16Bit( volatile uint16* val_cpu16
                                                                         ,const uint8 numVal_cu8
                                                                        )
{
    uint8 numValues_u8;

    for(numValues_u8 = 0; numValues_u8 < numVal_cu8; numValues_u8++)
    {
        /* skip the parity bit, but keep the sign */
        val_cpu16[numValues_u8] >>= (uint16)0x0001;
        /* check whether value is negative by checking the value of formerly bit 15. This bit is used    */
        /* because of problems inside CJ135 in case of ADC overrun which causes bit 13 equal 1 without   */
        /* being an negative value. Evaluating bit 15 works fine since bit is set when value is negative */
        if((val_cpu16[numValues_u8] & (uint16)0x4000) > (uint16)0x0000)
        {
            /* value was negative, set the highest bit */
            val_cpu16[numValues_u8] |= (uint16)0xE000;
        }
    }
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    Helper function for expanding several IP measurement values (14 bit) to 16 bit with respect
 *    to the original sign.
 * \n The parity bit (bit 0) and the IPOK bit are shifted out of the measurement values.
 *
 * \note This function will only work for IP measurement values because of IPOK part !!!
 *       This new function uses the changed variable type for measurement values and more CJ135
 *
 * \param[out]   *valCompl_cpu16   Pointer to the (complete) measurement values (contains IP and IPOK)
 * \param[in]    numVal_cu8        Number of measurement values which must be checked
 * \return     - none
 **********************************************************************************************************************
 */
static FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Expand14BitTo16Bit( volatile uint16* valCompl_cpu16
                                                                         ,const uint8 numVal_cu8
                                                                        )
{
    uint8 numValues_u8;

    for(numValues_u8 = 0; numValues_u8 < numVal_cu8; numValues_u8++)
    {
        /* skip the parity bit, but keep the sign */
        valCompl_cpu16[numValues_u8] >>= (uint16)0x0001;
        /* check whether value is negative */
        if((valCompl_cpu16[numValues_u8] & (uint16)0x4000) > (uint16)0x0000)
        {
            /* value was negative, set the highest bit */
            valCompl_cpu16[numValues_u8] |= (uint16)0x8000;
        }

        /* skip the IPOK bit, but keep the sign */
        valCompl_cpu16[numValues_u8] >>= (uint16)0x0001;
        /* check whether value is negative */
        if((valCompl_cpu16[numValues_u8] & (uint16)0x4000) > (uint16)0x0000)
        {
            /* value was negative, set the highest bit */
            valCompl_cpu16[numValues_u8] |= (uint16)0x8000;
        }
    }
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
