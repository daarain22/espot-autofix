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
#ifndef _NENGIND_CALC_PRIV_H                                 /* protect multiple includes              */
#define _NENGIND_CALC_PRIV_H                                 /* obsolete when consolidation is ready   */


/* Variant compiler switch */
#if(NENGIND_ENA_SY==1)


/**
 ***************************************************************************************************
 * \moduledescription
 ***************************************************************************************************
 */

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/



/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                         */

/* macros aus STDDEFME.H */

#if (SWSVW_ENGNDISPOPTM_SY == FALSE)

#define     MAXBYTE         ((uint8)(0xFFu))
#define     MINWORD         ((uint16)(0x0000u))

/* Markros für Datentypen */

#define Int16   sint16
#define Word    uint16
#define bit     bool
#define sint    sint32


/* define macros to use medc17 library functions                                                */
#define mul_Rx_U16U16_U16(x,y,n) (uint16) SrvB_MulShRight32 ((sint32)(uint16)(x), (sint32)(uint16)(y), (sint32)(uint16)(n))
#define mul_Rx_S16U16_S16(x,y,n) (sint16) SrvB_MulShRight16 ((sint32)((sint16)(x)), (sint32)(uint16)(y), (uint32)(uint16)(n))
#define mul_Rx_S16S16_S16(x,y,n) (sint16) SrvB_MulShRight32 ((sint32)((sint16)(x)),(sint32)( (sint16)(y)), (sint32)(uint16)(n))
#define mul_U16U16_U16(x,y)     (uint16) SrvB_Mul32  ((uint32)(x), (uint32)(y))
#define mul_S16S16_S16(x,y)     (sint16) SrvB_Mul16 ((sint32)((sint16)(x)),(sint32)( (sint16)(y)))
#define mul_R16_S16U16_S16(x,y) (sint16) SrvB_MulShRight16 ((sint32)((sint16)(x)), (sint32)(y), 16)
#define mul_R16_U16U16_U16(x,y) (uint16) SrvB_MulShRight32 ((sint32)(x), (sint32)(y), 16)
#define mul_R15_S16U16_S16(x,y) (sint16) SrvB_MulShRight16 ((sint32)((sint16)(x)),(sint32)(y), 15)
#define mul_R15_U16U16_U16(x,y) (uint16) SrvB_MulShRight32 ((uint16)(x), (uint16)(y), 15)
#define mul_R15_S16U16_S16(x,y) (sint16) SrvB_MulShRight16 ((sint32)((sint16)(x)),(sint32)(y), 15)

#define div_U32U16_U16(x,y)     (uint16) SrvB_Div32 ((uint32)(x), (uint16)(y))
#define div_S16U8_S16(x,y)      (sint16) SrvB_Div16 ((sint32)((sint16)(x)), (sint32)(y))
#define div_U16U16_U16(x,y)     (uint16) SrvB_Div32 ((uint32)(x), (uint32)(y))
#define div_S32S16_S16(x,y,z)     (sint16) SrvB_Div16 ( ((sint32)(x)<<16)+(Word)(y), (sint16)(z) )

#define add_U16U16_U16(x,y)     (uint16) SrvB_Add32 (x,y)
#define add_S16S16_S16(x,y)     (sint16) SrvB_Add16 ((sint32)((sint16)(x)),(sint32)( (sint16)(y)))
#define add_U16S16_U16(x,y)     (uint16) SrvB_Add32 ((sint32)(x),(sint32)( (sint16)(y)))
#define add_S16U16_S16(x,y)     (sint16) SrvB_Add16 ((sint32)((sint16)(x)), (sint32)(y))

#define sub_U16U16_S16(x,y)     (sint16) SrvB_Sub16 ((sint32)(x), (sint32)(y))
#define sub_U16U16_U16(x,y)     (uint16) SrvB_Sub32 ((sint32)(x), (sint32)(y))
#define sub_S16U16_S16(x,y)     (sint16) SrvB_Sub16 ((sint32)((sint16)(x)), (sint32)(y))
#define sub_S16S16_S16(x,y)     (sint16) SrvB_Sub16 ((sint32)((sint16)(x)), (sint32)((sint16)(y)))



/*******************************************************************************
********************************************************************************
*******************************************************************************/

/* macros to handle med9 DAMOS instructions for boolean values                */

#define GET_NEngInd_stPrae    (NEngInd_stPrae)
#define CLR_NEngInd_stPrae    (NEngInd_stPrae=FALSE)
#define SET_NEngInd_stPrae    (NEngInd_stPrae=TRUE)


#define GET_NEngInd_wped0_5   (NEngInd_wped0_5)
#define PUT_NEngInd_wped0_5(val)  (NEngInd_wped0_5=(val))


#define GET_NEngInd_stvfzg  (NEngInd_stvfzg)
#define PUT_NEngInd_stvfzg(val) (NEngInd_stvfzg=(val))


#define GET_NEngInd_stDWPed4s   (NEngInd_stDWPed4s)
#define CLR_NEngInd_stDWPed4s   (NEngInd_stDWPed4s=FALSE)
#define SET_NEngInd_stDWPed4s   (NEngInd_stDWPed4s=TRUE)


#define CLR_NEngInd_stDWPed4s_FF1   (NEngInd_stDWPed4s_FF1=FALSE)
#define SET_NEngInd_stDWPed4s_FF1   (NEngInd_stDWPed4s_FF1=TRUE)
#define GET_NEngInd_stDWPed4s_FF1   (NEngInd_stDWPed4s_FF1)

#define GET_NEngInd_stDWPed4s_TONV  (NEngInd_stDWPed4s_TONV)

#define GET_NEngInd_stPraeRes   (NEngInd_stPraeRes)
#define PUT_NEngInd_stPraeRes(val)  (NEngInd_stPraeRes=(val))

#define GET_B_autget    (B_autget)

#define PUT_NEngInd_stPraev(val)  (NEngInd_stPraev=(val))
#define GET_NEngInd_stPraev   (NEngInd_stPraev)

#define GET_NEngInd_stPraeResmn_TONV    (NEngInd_stPraeResmn_TONV)
#define GET_NEngInd_stPraeResmx_TONV    (NEngInd_stPraeResmx_TONV)

#define GET_B_ddzmd (B_ddzmd)

#define GET_B_fa    (B_fa)

#define GET_NEngInd_stwpedsch_TONV  (NEngInd_stwpedsch_TONV)

/************************************************************************/
/* macro for TurnOnDelay with variable time during counting             */
/************************************************************************/
/* - define OutBit only as static or global                             */
/* - OutBit is only the Bit-name without Macro-Extension (e.g.: B_out)  */
/* - setting of OutBit in ini-process depends on FDEF                   */
/************************************************************************/

#define TURN_ON_DEL_VAR(Cond, DelayTim, Kx_DELAYTIM, outbit1)    \
    if ( (Cond) )                                               \
    {                                                           \
        if ( (DelayTim) < (Kx_DELAYTIM) )                         \
        {                                                       \
            (DelayTim)++;                                       \
        }                                                       \
        else                                                    \
        {                                                       \
            (outbit1)=TRUE;                                        \
        }                                                       \
    }                                                           \
    else                                                        \
    {                                                           \
        (DelayTim) = 0;                                         \
        (outbit1)=FALSE;                                           \
    }


/***********************************************************************
*************** End Adapter *******************************************
***********************************************************************/



/************************************************************************/
/*                 Definitions for statemachine                         */
/************************************************************************/

#define A_Initialisierung           (uint8)0
#define A_ZustandkeinePraediktion1  (uint8)1
#define A_ZustandkeinePraediktion2  (uint8)2
#define A_ZustandkeinePraediktion3  (uint8)3
#define A_ZustandkeinePraediktion4  (uint8)4
#define A_Zustand11                 (uint8)11
#define A_Zustand12                 (uint8)12
#define A_Zustand13                 (uint8)13
#define A_Zustand21                 (uint8)21
#define A_Zustand31                 (uint8)31
#define A_Zustand32                 (uint8)32
#define A_Zustand33                 (uint8)33
#define A_Zustand34                 (uint8)34
#define A_Zustand41                 (uint8)41
#define A_Zustand42                 (uint8)42
#define A_Zustand43                 (uint8)43
#define A_Zustand44                 (uint8)44

#define U_Initialisierung_ZustandkeinePraediktion3  ( (NEngInd_nMotprae > NEngInd_nsollopn) && (NEngInd_n_mPLUSm <= NEngInd_nsollopn) && (NEngInd_nMotgef > NEngInd_nsolMINUSnllub) )

#define U_ZustandkeinePraediktionZustand11  (GET_NEngInd_stPrae)
#define U_ZustandkeinePraediktionInitialisierung (NEngInd_nMotgef <= NEngInd_nsolMINUSnllub)
#define U_ZustandkeinePraediktion1ZustandkeinePraediktion2 ( (NEngInd_nMotgef < NEngInd_nsolPLUSnllob) && (NEngInd_dnMotfm < (sint16)-40) && !GET_NEngInd_wped0_5 && !GET_NEngInd_stvfzg && (NEngInd_nMotprae > NEngInd_nsollopn) )
#define U_ZustandkeinePraediktion1ZustandkeinePraediktion3 ( (NEngInd_nMotprae <= NEngInd_nsollopn) )

#define U_ZustandkeinePraediktion3ZustandkeinePraediktion4 ( (NEngInd_nMotgef >= NEngInd_nsolPLUSnllob) || ((GET_NEngInd_stvfzg || GET_NEngInd_wped0_5)  && (NEngInd_nMotgef >= NEngInd_nsollopn)) )

#define U_ZustandkeinePraediktion4ZustandkeinePraediktion1 ( (NEngInd_dnMotpf < (sint16)100) && (NEngInd_dnMotpf > (sint16)-100) )

#define U_Zustand1Zustand2   (  ( !GET_NEngInd_stPrae && (NEngInd_nMotprae < NEngInd_nMaxopn)) || ( GET_NEngInd_stvfzg && (NEngInd_dnMotfm > (sint16)0) )   )


/* Macros Local To This Module                                          */
/* ===========================                                          */

#define SET_B_temp  (B_temp = TRUE)
#define CLR_B_temp  (B_temp = FALSE)
#define GET_B_temp  (B_temp)
#define PUT_B_temp(val) (B_temp = (val))

#endif 	/*  #if (SWSVW_ENGNDISPOPTM_SY == FALSE)*/
#endif  /* #if(NENGIND_ENA_SY==1) */

#endif
