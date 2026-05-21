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

static FUNC(uint16, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Htr_GetNearest( const uint16 low_cu16
                                                                       ,const uint16 val_cu16
                                                                       ,const uint16 high_cu16
                                                                       ,const uint8  idxDev_cu8
                                                                      );

static FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Htr_ExecTestPulse( const uint32 tiPlsDesiredUs_cu32
                                                                          ,const uint32 tiPerUs_cu32
                                                                          ,const uint8  idxDev_cu8
                                                                         );

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/*
 **********************************************************************************************************************
 * Constants
 **********************************************************************************************************************
 */


/* This table defines the allowed and not allowed DC ranges based on CJ135 operation mode */
#define  RBA_IOEXTCJ135_START_SEC_CONST_16
#include RBA_IOEXTCJ135_MEMMAP_H

static CONST(rba_IoExtCj135_HtrTbl_tst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_HtrSlopeSftTbl_cst =
{
    /*  -------------------------------------------------------------------------------------------------  */
    /*            rsng             flng  rsng  flng  rsng  flng  rsng  flng  rsng  flng  rsng  flng  rsng  */
    /*  -------------------------------------------------------------------------------------------------  */

    /* RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_BA */
    {
        RBA_IOEXTCJ135_10_DLY_US,  6400, 7578, 8420, 9780, 9990
    },
    /* RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_RCOFF_BA */
    {
        RBA_IOEXTCJ135_10_DLY_US,  6400, 7578, 9990
    },
    /* RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_CA */
    {
        RBA_IOEXTCJ135_10_DLY_US,  6400, 7280, 7450, 7726, 8420, 9780, 9990
    },
    /* RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_RCOFF_CA */
    {
        RBA_IOEXTCJ135_10_DLY_US,  6400, 7280, 7450, 7726, 9990
    },
    /* RBA_IOEXTCJ135_HTRTBL_SIZE_WARMUP */
    {
        RBA_IOEXTCJ135_268_DLY_US,  579,  934, 1245, 1600, 1911, 2266, 2577, 2932, 3243, 3598, 4006, 4264,
                                   4672, 4930, 5338, 5596, 6004, 6262, 6670, 6928, 7336, 7594, 8002, 8260,
                                   8668, 8926, 9334, 9592, 9990
    },
    /* RBA_IOEXTCJ135_HTRTBL_SIZE_NORM1 */
    {
        RBA_IOEXTCJ135_268_DLY_US,  581,  934, 1247, 1600, 1913, 2266, 2579, 2932, 3245, 3598, 3911, 4264,
                                   4577, 4930, 5243, 5596, 5909, 6262, 6575, 6928, 7241, 7594, 7907, 8260,
                                   8573, 8926, 9239, 9592, 9905
    },
    /* RBA_IOEXTCJ135_HTRTBL_SIZE_NORM2 */
    {
        RBA_IOEXTCJ135_268_DLY_US,  581,  934, 1247, 1600, 1913, 2266, 2579
    },
    /* RBA_IOEXTCJ135_HTRTBL_SIZE_NORM3 */
    {
        RBA_IOEXTCJ135_268_DLY_US,  581,  934, 1247, 1600, 1913, 2266, 2579, 2932, 3245, 3598, 3911, 4264,
                                   4577, 4930, 5243, 5596, 5909, 6262, 6575, 6928, 7241, 7594, 7907
    }
};

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_16
#include RBA_IOEXTCJ135_MEMMAP_H

/*
 **********************************************************************************************************************
 * Program Code
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * CJ135 interface for setting the duty cycle of heater signal of CJ135
 *
 * \param[in]    rDty_u32        Desired duty cycle
 * \param[in]    numChip_cu8     Number of selected chip (starts with 1 for device index 0)
 * \return       Std_ReturnType  E_OK in case desired chip exists else E_NOT_OK
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_SetHtrDty( const uint16 rDty_cu16
                                                                    ,const uint8  numChip_cu8
                                                                   )
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst    = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant  */
    uint8                         idxDev_u8  = 0;
    Std_ReturnType                xRetVal_u8 = E_OK;

    /* external interface, check for valid chip number */
    if ( Efx_IntervalClosed_u32_u8( (uint32)1
                                   ,(uint32)numChip_cu8
                                   ,(uint32)Pb_pcst->numDev_cu8
                                  )
       )
    {
        /* Naming correction as DE uses 1 as first chip and we use 0                    */
        /* decrement numChip_cu8 of the requested device for later usage as array index */
        idxDev_u8 = numChip_cu8 - 1;

        /* check if the device was successfully initialized during normal Ini function */
        if(rba_IoExtCj135_MskNoMatch_u8( rba_IoExtCj135_ChipError_aen[idxDev_u8][RBA_IOEXTCJ135_CHIPERR_DIAG_E]
                                           ,RBA_IOEXTCJ135_REGFAIL_INIT_E
                                          )
          )
        {
            /* enter pulse duration into buffer */
            rba_IoExtCj135_CfgHtr_ast[idxDev_u8].rDtyDesired_u16 = rDty_cu16;
        }
        else
        {
            /* set return value to E_NOT_OK, unknown signal has been selected */
            xRetVal_u8 = E_NOT_OK;
            /* set DET error */
            RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_SET_HTRDTY
                                           ,RBA_IOEXTCJ135_E_INIT_FAILED
                                           ,idxDev_u8
                                          )
        }
    }
    else
    {
        /* set return value to E_NOT_OK, unknown signal has been selected */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_SET_HTRDTY
                                       ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                       ,(numChip_cu8-1)
                                      )
    }

    return(xRetVal_u8);
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    This function is called in the IRQ signal interrupt to set the next duty cycle of the
 *    heater signal.
 * \n The signal edges are calculated with respect to CJ135 mode to fulfil the PWM
 *    signal requirements.
 *
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Htr_SetDuty(const uint8 idxDev_cu8)
{
    rba_IoExtCj135_Mode_ten     currMode_en         = rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].currMode_en;
    uint16 const*               htrSlopeSft_pcau16  = NULL_PTR;
    uint32                      tiPlsUs_u32         = 0;
    uint32                      tiPeriodUs_u32      = 0;
    uint32                      tiPlsDesiredUs_u32  = 0;
    uint32                      tiPlsAveragedUs_u32 = 0;
    uint16                      tiSlopeSft_u16      = 0;
    uint16                      tiPlsCalcUs_u16     = 0;
    uint16                      tiPlsModuloUs_u16   = 0;
    uint16                      tiDlyUs_u16         = 0;
    uint16                      tiMaxUs_u16         = 0;
    Std_ReturnType              valUnused_uo        = E_OK;
    uint8                       sizeArr_u8          = 0;
    uint8                       idxArr_u8           = 0;
    uint8                       idxAvlRegBuf_u8     = 0;
    uint8                       ctInterval_u8       = 0;
    uint8                       ctSpan_u8           = 0;

    /* check if PWM signal is accepted by sync PWM */
    valUnused_uo = rba_Gtm_SyncPwm_GetChSpan( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                             ,rba_IoExtCj135_HtrSig_caen[idxDev_cu8]
                                             ,&ctSpan_u8
                                            );

    /* check if new duty gets activated in next cycle */
    if(ctSpan_u8 == (uint8)0)
    {
        /* get available reg buffer */
        idxAvlRegBuf_u8 = rba_IoExtCj135_GetAvlBuf(rba_IoExtCj135_RegBnk_ast,idxDev_cu8);
        if( rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].htrMode_en == RBA_GTM_SYNCPWM_MODE_SYNCINT_E )
        {
            /* calculate period duration of heater signal */
            tiPeriodUs_u32 = (uint32)RBA_IOEXTCJ135_GTM_SYNCINT_PER_US * rba_IoExtCj135_numSpan_u8;

            /* calculate pulse duration based on desired tiPeriodUs_u32 (and limit to 100 %)*/
            /* IGNORE RULE 4119,4395: Result of floating point operation cast to an integral type.
               Conversions is intended - fractional part of the floating value is rounded towards zero */
            tiPlsDesiredUs_u32 = Mfx_Min_u32( (uint32) ( (   (   (float32)rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].rDtyDesired_u16
                                                               / (float32)RBA_IOEXTCJ135_100PERC
                                                             )
                                                           * (float32)tiPeriodUs_u32
                                                         )// + (float32)0.5f
                                                       )
                                             ,tiPeriodUs_u32
                                            );

            /* limit period duration to 99.5 % in last interval */
            /* IGNORE RULE 4119: Result of floating point operation cast to an integral type.
               Conversions is intended - fractional part of the floating value is rounded towards zero */
            tiPlsUs_u32 = Mfx_Min_u32( tiPlsDesiredUs_u32
                                      ,(  (((uint32)(rba_IoExtCj135_numSpan_u8 - 1)) * RBA_IOEXTCJ135_GTM_SYNCINT_PER_US)
                                        + ((uint32)((float32)RBA_IOEXTCJ135_GTM_SYNCINT_PER_US * (float32)0.995f))
                                       )
                                     );

            /* check if a Test pulse request is present or running (and not finished already) */
            if(rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] > RBA_IOEXTCJ135_TSTPLS_EXEC_E)
            {
                /* call Test pulse execution function */
                tiPlsUs_u32 = rba_IoExtCj135_Htr_ExecTestPulse( tiPlsUs_u32
                                                               ,tiPeriodUs_u32
                                                               ,idxDev_cu8
                                                              );
            }
        }
        else
        {
            /* calculate period duration of heater signal */
            tiPeriodUs_u32 = (uint32)RBA_IOEXTCJ135_IRQDIST_US * rba_IoExtCj135_numSpan_u8;

            /* calculate pulse duration based on RBA_IOEXTCJ135_IRQDIST_US */
            /* IGNORE RULE 4119,4395: Result of floating point operation cast to an integral type.
               Conversions is intended - fractional part of the floating value is rounded towards zero */
            tiPlsDesiredUs_u32 = Mfx_Min_u32( (uint32) ( (   (  (float32)rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].rDtyDesired_u16
                                                              / (float32)(float32)RBA_IOEXTCJ135_100PERC
                                                             )
                                                           * (float32)tiPeriodUs_u32
                                                         )// + (float32)0.5f
                                                       )
                                             ,tiPeriodUs_u32
                                            );

            /* check if pulse averaging is desired and the desired pulse is between >0% <100% duty */
            if(  ( TRUE == rba_IoExtCj135_CfgHtrAvgOn_b )
               &&( tiPlsDesiredUs_u32 < tiPeriodUs_u32 )
               &&( tiPlsDesiredUs_u32 > (uint32)0 )
              )
            {
                /* calculate the new pulse length and limit against borders
                   (tiPeriodUs_u32 - 1) in the limit function is used to prevent 100% duty */
                /* MR12 RULE 10.4,10.8 VIOLATION: A composite expression of 'essentially signed' type
                   is being cast to a different type category, 'unsigned'.
                   This is a desired calculation for averagign function.
                   The pulse duration needs to be possibli extended or shorten. Therefore a signed operation is neccessary */
                tiPlsAveragedUs_u32 = (uint32)Mfx_Limit_s32(  (  (sint32)tiPlsDesiredUs_u32
                                                               + (rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDevPlsLenUs_s32)
                                                              )
                                                            , 0
                                                            , (sint32)(tiPeriodUs_u32 - 1)
                                                           );
                /* copy new desired pulse length */
                tiPlsDesiredUs_u32 = tiPlsAveragedUs_u32;
            }

            /* copy the desired pulse length */
            tiPlsUs_u32 = tiPlsDesiredUs_u32;

            /* check if a Test pulse request is present or running (and not finished already) */
            if(rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] > RBA_IOEXTCJ135_TSTPLS_EXEC_E)
            {
                /* call Test pulse execution function */
                tiPlsUs_u32 = rba_IoExtCj135_Htr_ExecTestPulse( tiPlsUs_u32
                                                               ,tiPeriodUs_u32
                                                               ,idxDev_cu8
                                                              );
                /* We are in active mode then the test pulse state is set below */
            }

            /* check if desired duty can be generated */
            if ( tiPlsUs_u32 < tiPeriodUs_u32 )
            {
                /* program delay and pulse duration depending on CJ135 mode */
                /* select heater slope shift table depend on operation mode */
                switch(currMode_en)
                {
                    /* in switch on mode */
                    case RBA_IOEXTCJ135_MODE_SWTON_E:
                    {
                        /* check if this is a BA step ASIC */
                        if(rba_IoExtCj135_IsBAStep(idxDev_cu8))
                        {
                            /* check if RCODMEASOFF Flag is set */
                            if(rba_IoExtCj135_Vreg_IsSet( idxDev_cu8
                                                         ,idxAvlRegBuf_u8
                                                         ,RBA_IOEXTCJ135_SWTONRCODMEASOFF_MSK
                                                        )
                              )
                            {
                                /* use RCODMEASOFF Timing for BA step */
                                htrSlopeSft_pcau16 = rba_IoExtCj135_HtrSlopeSftTbl_cst.swtOnRcOffBa_cau16;
                                /* set number of array elements */
                                sizeArr_u8 = RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_RCOFF_BA;
                            }
                            else
                            {
                                /* use switch on timing for BA step */
                                htrSlopeSft_pcau16 = rba_IoExtCj135_HtrSlopeSftTbl_cst.swtOnBa_cau16;
                                /* set number of array elements */
                                sizeArr_u8 = RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_BA;
                            }
                        }
                        else /* this is a CA step ASIC */
                        {
                            if(rba_IoExtCj135_Vreg_IsSet( idxDev_cu8
                                                         ,idxAvlRegBuf_u8
                                                         ,RBA_IOEXTCJ135_SWTONRCODMEASOFF_MSK
                                                        )
                              )
                            {
                                /* use RCODMEASOFF Timing for CA Step */
                                htrSlopeSft_pcau16 = rba_IoExtCj135_HtrSlopeSftTbl_cst.swtOnRcOffCa_cau16;
                                /* set number of array elements */
                                sizeArr_u8 = RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_RCOFF_CA;
                            }
                            else
                            {
                                /* use switch on timing for CA step */
                                htrSlopeSft_pcau16 = rba_IoExtCj135_HtrSlopeSftTbl_cst.swtOnCa_cau16;
                                /* set number of array elements */
                                sizeArr_u8 = RBA_IOEXTCJ135_HTRTBL_SIZE_SWTON_CA;
                            }
                        }
                    }
                    break;

                    /* in normal 1 mode */
                    case RBA_IOEXTCJ135_MODE_NORM1_E:
                    {
                        /* use normal 1 timing */
                        htrSlopeSft_pcau16 = rba_IoExtCj135_HtrSlopeSftTbl_cst.norm1_cau16;
                        /* set number of array elements */
                        sizeArr_u8 = RBA_IOEXTCJ135_HTRTBL_SIZE_NORM1;
                    }
                    break;

                    /* in normal 2 mode */
                    case RBA_IOEXTCJ135_MODE_NORM2_E:
                    {
                        /* use normal 2 timing */
                        htrSlopeSft_pcau16 = rba_IoExtCj135_HtrSlopeSftTbl_cst.norm2_cau16;
                        /* set number of array elements */
                        sizeArr_u8 = RBA_IOEXTCJ135_HTRTBL_SIZE_NORM2;
                    }
                    break;

                    /* in normal 3 mode */
                    case RBA_IOEXTCJ135_MODE_NORM3_E:
                    {
                        /* small duty bug fix for normal 3 operation */
                        /* check if normal 3 Timing shall be used (N3MEASACTV Bit set in virtual register) */
                        if(rba_IoExtCj135_Vreg_IsSet(idxDev_cu8,idxAvlRegBuf_u8,RBA_IOEXTCJ135_N3MEASACTV_MSK))
                        {
                            /* use normal 3 timing */
                            htrSlopeSft_pcau16 = rba_IoExtCj135_HtrSlopeSftTbl_cst.norm3_cau16;
                            /* set number of array elements */
                            sizeArr_u8 = RBA_IOEXTCJ135_HTRTBL_SIZE_NORM3;
                        }
                        else
                        {
                            /* use normal 1 timing */
                            htrSlopeSft_pcau16 = rba_IoExtCj135_HtrSlopeSftTbl_cst.norm1_cau16;
                            /* set number of array elements */
                            sizeArr_u8 = RBA_IOEXTCJ135_HTRTBL_SIZE_NORM1;
                        }
                    }
                    break;

                    /* in WarmUp mode or default */
                    case RBA_IOEXTCJ135_MODE_WRMUP_E:
                    default:
                    {
                        /* use normal WarmUp timing */
                        htrSlopeSft_pcau16 = rba_IoExtCj135_HtrSlopeSftTbl_cst.warmUp_cau16;
                        /* set number of array elements */
                        sizeArr_u8 = RBA_IOEXTCJ135_HTRTBL_SIZE_WARMUP;
                    }
                    break;
                }

                /* read requested pulse duration start delay */
                tiDlyUs_u16 = rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDlyUs_u16;

                /* read maximum pulse duration from data table subtract the offset value */
                tiMaxUs_u16 = htrSlopeSft_pcau16[sizeArr_u8 - 1] -
                    rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsEnterUs_u16;

                /* calculate number of 9990us intervals (without delay!) */
                ctInterval_u8 = (uint8)((tiPlsUs_u32 + (uint32)tiDlyUs_u16) / (uint32)RBA_IOEXTCJ135_IRQDIST_US);

                /* calculate the pulse duration modulo value */
                tiPlsModuloUs_u16 = (uint16)((tiPlsUs_u32 + (uint32)tiDlyUs_u16) % (uint32)RBA_IOEXTCJ135_IRQDIST_US);

                /* now check if the modulo pulse time is longer than end limitation of a interval
                   if so, the interval borders have to be checked against violation */
                if( tiPlsModuloUs_u16 >= tiMaxUs_u16 )
                {
                    /* calculate distance to end limitation of this interval and the shift target of next interval */
                    if(  ((uint16)( tiPlsModuloUs_u16 - tiMaxUs_u16 ))
                       > ((uint16)( RBA_IOEXTCJ135_IRQDIST_US - tiPlsModuloUs_u16 ) + tiDlyUs_u16 )
                      )
                    {
                        /* the end of the desired pulse is more close to the shift target of the next interval
                           so set the pulse end (duration) to shift target value of next interval */
                        tiPlsCalcUs_u16 = tiDlyUs_u16;
                        /* value is shifted to next interval */
                        ctInterval_u8 ++;
                    }
                    else
                    {
                        /* the end of the desired pulse end is more close to end limitation
                           so set the pulse end (duration) to end limitation value of this interval */
                        tiPlsCalcUs_u16 = tiMaxUs_u16;
                    }
                }
                else if( tiPlsModuloUs_u16 <= tiDlyUs_u16 )
                {
                    /* the pulse end is at begin of a new interval but before the shift value */
                    /* calculate distance to end limitation of last interval
                       and compare this with the distance to next shift target value */
                    if(  ((uint16)( RBA_IOEXTCJ135_IRQDIST_US - tiMaxUs_u16 ) +  tiPlsModuloUs_u16 )
                       > ((uint16)( tiDlyUs_u16 - tiPlsModuloUs_u16 ))
                      )
                    {
                        /* desired pulse is more close to shift target of this interval
                           so set the pulse end (duration) to shift target value of this interval */
                        tiPlsCalcUs_u16 = tiDlyUs_u16;
                    }
                    else
                    {
                        /* the desired pulse end is more close to the end limitation of last interval
                           so set the pulse end (duration) to the end limitation value of last interval */
                        tiPlsCalcUs_u16 = tiMaxUs_u16;
                        /* value is shifted to previous interval
                          (but make sure the interval counter is above zero) */
                        if(ctInterval_u8 > 0)
                        {
                            /* decrement interval counter */
                            ctInterval_u8 --;
                        }
                    }
                }
                else
                {
                    /* pulse end is inside of interval borders and can be handled by normal table */
                    tiPlsCalcUs_u16 = tiPlsModuloUs_u16;

                    /* Load index from last interval search (and limit to max index) */
                    idxArr_u8 = Mfx_Min_u8(rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].slpSftIdx_u8, sizeArr_u8 - 1);

                    /* calculate power stage dependent shift offset */
                    if(rba_IoExtCj135_TstBitSet_u8(idxArr_u8,0x01))
                    {
                        /* add offset for entering a forbidden area */
                        tiSlopeSft_u16 = htrSlopeSft_pcau16[idxArr_u8] -
                            rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsEnterUs_u16;
                    }
                    else
                    {
                        /* add offset for leaving a forbidden area */
                        tiSlopeSft_u16 = htrSlopeSft_pcau16[idxArr_u8] -
                            rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsLeaveUs_u16;
                    }

                    /* check for underflow, then the calculated value would be very big */
                    if(tiSlopeSft_u16 > tiPeriodUs_u32)
                    {
                        /* limit the shifted slope to delay time */
                        tiSlopeSft_u16 = rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDlyUs_u16;
                    }

                    /* Search for tiPlsCalcUs_u16 */
                    if (tiPlsCalcUs_u16 > tiSlopeSft_u16)
                    {
                        /* tiPlsCalcUs_u16 (tiPlsModuloUs_u16) is checked to be less than htrSlopeSft_pcau16
                           max value so this operation can not run out array borders */
                        do
                        {
                            ++idxArr_u8;

                            /* calculate power stage dependent shift offset */
                            if(rba_IoExtCj135_TstBitSet_u8(idxArr_u8,0x01))
                            {
                                /* add offset for entering a forbidden area */
                                tiSlopeSft_u16 = htrSlopeSft_pcau16[idxArr_u8] -
                                    rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsEnterUs_u16;
                            }
                            else
                            {
                                /* add offset for leaving a forbidden area */
                                tiSlopeSft_u16 = htrSlopeSft_pcau16[idxArr_u8] -
                                    rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsLeaveUs_u16;
                            }
                        }
                        while (tiPlsCalcUs_u16 >= tiSlopeSft_u16);
                        /* since the array index is set to a value what is equal or greater than tiPlsCalcUs_u16
                           decrease the array index by one */
                        --idxArr_u8;
                    }
                    else
                    {
                        if (tiPlsCalcUs_u16 < tiSlopeSft_u16)
                        {
                            /* tiPlsCalcUs_u16 less than htrSlopeSft_pcau16[idxArr_u8] value
                               and tiPlsCalcUs_u16 can not be less than htrSlopeSft_pcau16[0]
                               so this operation can not run out array borders */
                            do
                            {
                                --idxArr_u8;

                                /* calculate power stage dependent shift offset */
                                if(rba_IoExtCj135_TstBitSet_u8(idxArr_u8,0x01))
                                {
                                    /* add offset for entering a forbidden area */
                                    tiSlopeSft_u16 = htrSlopeSft_pcau16[idxArr_u8] -
                                        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsEnterUs_u16;
                                }
                                else
                                {
                                    /* add offset for leaving a forbidden area */
                                    tiSlopeSft_u16 = htrSlopeSft_pcau16[idxArr_u8] -
                                        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsLeaveUs_u16;
                                }

                                /* check for underflow, then the calculated value would be very big */
                                if(tiSlopeSft_u16 > tiPeriodUs_u32)
                                {
                                    /* limit the shifted slope to delay time */
                                    tiSlopeSft_u16 = rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDlyUs_u16;
                                }
                            }
                            while (tiPlsCalcUs_u16 < tiSlopeSft_u16);
                        }
                    }

                    /* Store index for next interval search */
                    rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].slpSftIdx_u8 = idxArr_u8;

                    /* check if idxArr_u8 is odd, in this case tiPlsCalcUs_u16 is a forbidden pulse length */
                    if(rba_IoExtCj135_TstBitSet_u8(idxArr_u8,0x01))
                    {
                        /* find the closest allowed pulse length */
                        tiPlsCalcUs_u16 =
                            rba_IoExtCj135_Htr_GetNearest( (   htrSlopeSft_pcau16[idxArr_u8]
                                                             - rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsEnterUs_u16
                                                           )
                                                          ,tiPlsCalcUs_u16
                                                          ,(   htrSlopeSft_pcau16[idxArr_u8+1]
                                                             - rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsLeaveUs_u16
                                                           )
                                                          ,idxDev_cu8
                                                         );
                    }
                }
                /* add interval count to desired pulse length */
                tiPlsUs_u32 = (uint32)tiPlsCalcUs_u16 + ((uint32)RBA_IOEXTCJ135_IRQDIST_US * ctInterval_u8);
                /* now check for maximum pulse length */
                if(tiPlsUs_u32 > (tiPeriodUs_u32 - (uint32)(RBA_IOEXTCJ135_IRQDIST_US - tiMaxUs_u16)))
                {
                    tiPlsUs_u32 = (tiPeriodUs_u32 - (uint32)(RBA_IOEXTCJ135_IRQDIST_US - tiMaxUs_u16));
                }
                /* since the rba_Gtm_SyncPwm_SetPls handles the delay itself -> remove offset */
                tiPlsUs_u32 -= tiDlyUs_u16;
            }
            else  /* requested duty was to big */
            {
                /* in case 100% or more are requested set duty to 100 % */
                tiPlsUs_u32 = tiPeriodUs_u32;
            }

            /* check if pulse averaging is desired */
            if(TRUE == rba_IoExtCj135_CfgHtrAvgOn_b)
            {
                /* calculate the difference between desired pulse and executed (possibly limited) pulse.
                   since the max possible pulse length is 99900 us the cast operation is within positive values */
                rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDevPlsLenUs_s32 = (sint32)tiPlsDesiredUs_u32
                                                                        - (sint32)tiPlsUs_u32;
            }
            else
            {
                /* else no averaging: set deviation to zero */
                rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDevPlsLenUs_s32 = 0;
            }

/* for debugging only */
#ifdef RBA_IOEXTCJ135_CFG_DEBUG
                rba_IoExtCj135_CfgHtrDbg_ast[idxDev_cu8].tiMaxUs_u16         = tiMaxUs_u16;
                rba_IoExtCj135_CfgHtrDbg_ast[idxDev_cu8].tiPlsDesiredUs_u32  = tiPlsDesiredUs_u32;
                rba_IoExtCj135_CfgHtrDbg_ast[idxDev_cu8].tiPlsAveragedUs_u32 = tiPlsAveragedUs_u32;
                rba_IoExtCj135_CfgHtrDbg_ast[idxDev_cu8].tiPlsModuloUs_u16   = tiPlsModuloUs_u16;
                rba_IoExtCj135_CfgHtrDbg_ast[idxDev_cu8].ctInterval_u8       = ctInterval_u8;
#endif
        }

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG

        /* first execute discrete diagnosis if configured */
        rba_IoExtCj135_DiagHtrStg( idxDev_cu8
                                  ,&tiPlsUs_u32
                                 );
#endif /* # endif RBA_IOEXTCJ135_DISCRETE_DIAG */

        /* make a copy of last value before this is changed to actual value  */
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiLastHighUs_u32 = rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiHighUs_u32;
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiLastLowUs_u32  = rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiLowUs_u32;

        /* save desired pulse duration and period */
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiHighUs_u32   = tiPlsUs_u32;
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiPeriodUs_u32 = tiPeriodUs_u32;
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiLowUs_u32    = (tiPeriodUs_u32 - tiPlsUs_u32);

        /* set duty (pulse duration) */
        valUnused_uo = rba_Gtm_SyncPwm_SetChPls( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                ,rba_IoExtCj135_HtrSig_caen[idxDev_cu8]
                                                ,tiPlsUs_u32
                                               );

#ifdef RBA_IOEXTCJ135_ADC_CFG
        /* check if ADC Trigger is configured in GTM
           and a dataset is available */
        if(rba_IoExtCj135_AdcTrigSig_caen[idxDev_cu8] < RBA_GTM_NUM_SYNCPWMOUT_E)
        {
            /* check if current pulse is long enough for ADC trigger */
            if(tiPlsUs_u32 >= rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiAdcTrigMinUs_u32)
            {
                /* set ADC trigger pulse duration */
                valUnused_uo = rba_Gtm_SyncPwm_SetChPls( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                        ,rba_IoExtCj135_AdcTrigSig_caen[idxDev_cu8]
                                                        ,(  tiPlsUs_u32
                                                          - rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiAdcTrigOfsUs_u32
                                                         )
                                                       );
            }
            else
            {
                /* set ADC trigger pulse duration = zero */
                valUnused_uo = rba_Gtm_SyncPwm_SetChPls( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                        ,rba_IoExtCj135_AdcTrigSig_caen[idxDev_cu8]
                                                        ,0
                                                       );
            }
        }
#endif
    }

#ifdef RBA_IOEXTCJ135_CFG_DEBUG
    /* for debugging only */
    rba_IoExtCj135_CfgHtrDbg_ast[idxDev_cu8].ctSpan_u8 = ctSpan_u8;
#endif /* # endif RBA_IOEXTCJ135_CFG_DEBUG */

    (void)valUnused_uo; /* Avoid unused variable warning */
}

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 *    CJ135 internal interface for notifying the actual CJ135 mode to the heater functionality.
 * \n The mode is important for adjusting the heater signal edges and delayed start of heater signal.
 *
 * \param[in]    newMode_cen      New CJ135 mode valid in next (!) IRQ cycle
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE)  rba_IoExtCj135_Htr_SetMode( const rba_IoExtCj135_Mode_ten newMode_cen
                                                            ,const uint8 idxDev_cu8
                                                           )
{
    /* get configuration values */
    rba_IoExtCj135_Mode_ten newMode_en   = newMode_cen;
    Std_ReturnType          valUnused_uo = E_OK;

    /* Because of new operation mode NORMAL3 the limitation of valid operation mode becomes dependent on ASIC step
       For device BA step, the value CJ135_MODE_UNUSED is equal 0x6 and CJ135_MODE_NORMAL3 does not exist
       For devices of step CA, the value CJ135_MODE_UNUSED is equal 0x8 and CJ135_MODE_NORMAL3 is equal 0x6          */

    if(rba_IoExtCj135_IsBAStep(idxDev_cu8))
    {
        /* translate for C0 Sample RBA_IOEXTCJ135_MODE_NORM3_E
           (was CJ135_MODE_FAIL at C0 sample) to RBA_IOEXTCJ135_MODE_UNUSED_E */
        if (newMode_en >= RBA_IOEXTCJ135_MODE_NORM3_E)
        {
            newMode_en = RBA_IOEXTCJ135_MODE_UNUSED_E;
        }
    }

    /* check if mode is changing */
    if ( newMode_en != rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].currMode_en )
    {
        if ( (newMode_en >= RBA_IOEXTCJ135_MODE_SWTON_E) && (newMode_en <= RBA_IOEXTCJ135_MODE_NORM3_E) )
        {
            /* distinguish for different modes which require a delay and check for minimum limit */
            if (  (newMode_en == RBA_IOEXTCJ135_MODE_SWTON_E)
                ||(rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsLeaveUs_u16 > (RBA_IOEXTCJ135_268_DLY_US - RBA_IOEXTCJ135_10_DLY_US))
               )
            {
                /* set required delay (without offset) */
                rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDlyUs_u16 = RBA_IOEXTCJ135_10_DLY_US;
            }
            else
            {
                /* set required delay (take offset into account) */
                rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDlyUs_u16 =
                    (RBA_IOEXTCJ135_268_DLY_US - rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiSftOfsLeaveUs_u16);
            }
            /* prepare Mode for PWM */
            rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].htrMode_en = RBA_GTM_SYNCPWM_MODE_SYNC_E;

        }  /* end if condition */
        else /* RBA_IOEXTCJ135_MODE_IDLE_E, RBA_IOEXTCJ135_MODE_FAIL_E and RBA_IOEXTCJ135_MODE_UNUSED_E */
        {
            /* for further calculation it is necessary to set the delay in int sync mode
               (function is limited to 10us -> so set delay to 10 us) */
            rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDlyUs_u16 = RBA_IOEXTCJ135_10_DLY_US;

            /* prepare Mode for PWM */
            rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].htrMode_en = RBA_GTM_SYNCPWM_MODE_SYNCINT_E;
        }

        /* set desired delay */
        valUnused_uo = rba_Gtm_SyncPwm_SetChDly( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                ,rba_IoExtCj135_HtrSig_caen[idxDev_cu8]
                                                ,(uint32)rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDlyUs_u16
                                               );

#ifdef RBA_IOEXTCJ135_ADC_CFG

        /* check if ADC Trigger is configured in GTM */
        if(rba_IoExtCj135_AdcTrigSig_caen[idxDev_cu8] < RBA_GTM_NUM_SYNCPWMOUT_E)
        {
            /* set ADC trigger pulse duration */
            valUnused_uo = rba_Gtm_SyncPwm_SetChDly( rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl
                                                    ,rba_IoExtCj135_AdcTrigSig_caen[idxDev_cu8]
                                                    ,(uint32)rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDlyUs_u16
                                                   );
        }

#endif
    } /* end if condition - ( newMode_en != rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].currMode_en ) */

    /* set new mode */
    rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].currMode_en = newMode_en;

    (void)valUnused_uo; /* Avoid unused variable warning */
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * This function checks the lower and upper border and then the distance between
 * them and assigns this value.
 *
 * \param[in]    low_cu16        Lower border of value
 * \param[in]    val_cu16        Value to be compared
 * \param[in]    high_cu16       Upper border of value
 * \return       uint16          Assigned value
 **********************************************************************************************************************
 */
static FUNC(uint16, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Htr_GetNearest( const uint16 low_cu16
                                                                       ,const uint16 val_cu16
                                                                       ,const uint16 high_cu16
                                                                       ,const uint8  idxDev_cu8
                                                                      )
{
    uint16 retVal_u16 = 0;

    /* check against upper and lower border */
    if((val_cu16 > low_cu16) && (val_cu16 < high_cu16))
    {
        /* check for test pulse command */
        if(rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] == RBA_IOEXTCJ135_TSTPLS_SET_E)
        {
            /* check if the test pulse active time was requested */
            if( val_cu16 == (  rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiTstPlsActUs_u16
                             + rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiDlyUs_u16
                            )
              )
            {
                /* then use high threshold */
                retVal_u16 = high_cu16;
            }
            else /* no, this was a test pulse Idle request */
            {
                /* use the low threshold */
                retVal_u16 = low_cu16;
            }
        }
        else
        {
            /* check distance to lower/upper border */
            if ( (val_cu16 - low_cu16) > (high_cu16 - val_cu16) )
            {
                retVal_u16 = high_cu16;
            }
            else
            {
                retVal_u16 = low_cu16;
            }
        }
    }
    else /* else do not change the value */
    {
        retVal_u16 = val_cu16;
    }

    return(retVal_u16);
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H
/**
 **********************************************************************************************************************
 *
 * Set a request for test pulse generation
 *
 * \param[in]    tiDurUs_cu16     Desired test pulse duration in us
 * \param[in]    idxDev_cu8       Index of selected device
 * \return     - none
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Htr_TstPulse( const uint8 idxDev_cu8 )
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */

    /* check test pulse post build data set is present for this power stage */
    if(Pb_pcst->tiTstPls_cpcast  != NULL_PTR)
    {
        /* set duration of test pulse required */
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiTstPlsActUs_u16  = Pb_pcst->tiTstPls_cpcast[idxDev_cu8].tiTstPlsActUs_cu16;
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiTstPlsIdleUs_u16 = Pb_pcst->tiTstPls_cpcast[idxDev_cu8].tiTstPlsIdleUs_cu16;
        /* set request for test pulse */
        rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] = RBA_IOEXTCJ135_TSTPLS_REQ_E;
    }
    else
    {
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiTstPlsActUs_u16  = 0;
        rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiTstPlsIdleUs_u16 = 0;
    }
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/**
 **********************************************************************************************************************
 *
 * Execute request for test pulse generation
 *
 * \param[in]    tiPlsDesiredUs_cu32 Desired pulse duration in us
 * \param[in]    tiPerUs_cu32        Period duration in us
 * \param[in]    idxDev_cu8          Device Index
 * \return     - tiPlsCalcUs_u32  Calculated pulse duration
 **********************************************************************************************************************
 */

static FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Htr_ExecTestPulse( const uint32 tiPlsDesiredUs_cu32
                                                                          ,const uint32 tiPerUs_cu32
                                                                          ,const uint8  idxDev_cu8
                                                                         )
{
    uint32 tiPlsCalcUs_u32 = tiPlsDesiredUs_cu32;

    /* test pulse request state machine */
    switch(rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8])
    {
        /* check for test pulse command */
        case RBA_IOEXTCJ135_TSTPLS_REQ_E:
        {
#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
            /* the test pulse can only be executed if the diagnosis queue is empty
               or in case the test pulse request has been accepted from discrete diagnosis function already
               (second call indicator)

               NOTE: In case integrated power stages are used together with discrete power stages, the
                     second call indicator is set for integrated power stages in ini function already.
                     This is to prevent waiting to the queue empty condition for integrated power stages.
             */
            if(  (TRUE == rba_IoExtCj135_stQueueEmpty_b)
               ||(TRUE == rba_IoExtCj135_stDiaBuf_ast[idxDev_cu8].st2NdTestPulse_b)
              )
            {
#endif          /* check if the desired pulse duration is smaller than minimum active test pulse duration */
                if(tiPlsDesiredUs_cu32 < (uint32)rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiTstPlsActUs_u16)
                {
                    /* then use test pulse duration active */
                    tiPlsCalcUs_u32 = Mfx_Min_u32( (uint32)rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiTstPlsActUs_u16
                                                  ,tiPerUs_cu32
                                                 );
                }
                else
                {
                    /* check if the desired pulse duration is bigger than minimum idle test pulse duration */
                    if(  ( tiPerUs_cu32 - tiPlsDesiredUs_cu32 )
                       < ( (uint32)rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiTstPlsIdleUs_u16 )
                      )
                    {
                        /* use test pulse duration idle */
                        tiPlsCalcUs_u32 = tiPerUs_cu32 - (uint32)rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiTstPlsIdleUs_u16;
                    }
                    /* else the desired pulse duration is not modified */
                }

                /* later on in case of slope shifting the desired test pulse duration needs to be compared again
                   but this is done in the rba_IoExtCj135_Htr_GetNearest function */

                /* independent of the modification of the desired pulse duration
                   change test pulse request state to SET */
                rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] = RBA_IOEXTCJ135_TSTPLS_SET_E;

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
            }
#endif
        }
        break;

        /* set Test pulse to Run condition */
        case RBA_IOEXTCJ135_TSTPLS_SET_E:
        {
            /* as long as no information about the copy state is available we assume
               the test pulse information has been copied to the GTM now and Test pulse is Running in this cycle.
               (later on there should be a function provided by GTM to distinguish  if data has been copied to GTM registers)
             */
            rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] = RBA_IOEXTCJ135_TSTPLS_RUN_E;
        }
        break;

        /* check if Test pulse has been executed */
        case RBA_IOEXTCJ135_TSTPLS_RUN_E:
        {
            rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] = RBA_IOEXTCJ135_TSTPLS_EXEC_E;
        }
        break;

        default:
        {
            /* do nothing */
        }
        break;
    }

    return(tiPlsCalcUs_u32);
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/*! @} */
