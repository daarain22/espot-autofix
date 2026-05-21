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


/* Include Headerfiles */
/* =================== */
#include "common.h"

#include "Bfx.h"
#include "dsm.h"
#include "srv_ascetservices.h"
#include "dsm_ascetservices.h"
#include "syc.h"  /* Header file containing different ECU states */
#include "srvb.h"

#include "cdrv_memlay.h"        /* Complex Driver specific memory layout */

#include "mfpsdia_dat.h"    /* DAMOS definitions and declarations    */
#include "mfpsdia_msg.h"    /* Messages of PaVaSt  */

#include "mfpsdia_conf.h"   /* MDG1 or Mx17 defines */

#include "fsc.h"

#ifndef SY_2HDP2
#error >>>> 'SY_2HDP2' undefined!
#else
# if ( (SY_2HDP2 != 0) && (SY_2HDP2 != 1))
#error >>>> 'SY_2HDP2' invalid configuration !
#endif
#endif

#ifndef INJGDI_NUMPRESCIR_SY
#error >>>> 'INJGDI_NUMPRESCIR_SY' undefined!
#else
# if ( (INJGDI_NUMPRESCIR_SY != 1) && (INJGDI_NUMPRESCIR_SY != 2))
#error >>>> 'INJGDI_NUMPRESCIR_SY' invalid configuration !
#endif
#endif

#ifndef MDG1MSGCNCPT_SC
#error >>>> 'MDG1MSGCNCPT_SC' undefined!
#else
# if ( (MDG1MSGCNCPT_SC != 0) && (MDG1MSGCNCPT_SC != 1))
#error >>>> 'MDG1MSGCNCPT_SC' invalid configuration !
#endif
#endif

#define MFPSDIA_NUM (INJGDI_NUMPRESCIR_SY * (SY_2HDP2 + 1))
#if (MFPSDIA_NUM > 2)
#error >>>> Number of MSV is greater than 2. This configuration is not supported!
#endif

#ifndef ECU_GENR_SY
    #error >>>> 'ECU_GENR_SY' not defined!
#endif

#define MFPSDIA_CNTFAULTPATH_IC         3

/* FSCQCV_POS_CE_LOSSCLK is the bitposition of the clock error bit  */
#ifndef FSCQCV_POS_CE_LOSSCLK
#define FSCQCV_POS_CE_LOSSCLK  MFPS_FSCQCV_POS_CE_LOSSCLK
#else
# if (FSCQCV_POS_CE_LOSSCLK != MFPS_FSCQCV_POS_CE_LOSSCLK)
#error >>>> FSCQCV_POS_CE_LOSSCLK is different defined twice
#endif
#endif

/* MFPSDIA_CERR_LOSSCLK_MSK is the mask of the clock error */
#define MFPSDIA_CERR_LOSSCLK_MSK     ( 1 << FSCQCV_POS_CE_LOSSCLK   )

#if(MDG1MSGCNCPT_SC==0) /* No TM1 step 2 */
/* mfpsdia_efMsv_u8_msg does not exist therefore define mfpsdia_efMsv_u8 */
#define mfpsdia_efMsv_u8_msg mfpsdia_efMsv_u8
/* MfPsDia_bstClockOk_msg does not exist therefore define Macros for MfPsDia_bstClockOk */
#define SET_MfPsDia_bstClockOk_msg SET_MfPsDia_bstClockOk
#define CLR_MfPsDia_bstClockOk_msg CLR_MfPsDia_bstClockOk
#define GET_MfVlv_bReCurEnbl_msg GET_MfVlv_bReCurEnbl
#endif  /* #if(MDG1MSGCNCPT_SC==0) */

/* Prototypes of the processes */
CODE_SLOW(void MfPsDia_Proc_Ini(void));
CODE_FAST(void MfPsDia_Proc_10ms(void));
CODE_FAST(void MfPsDia_Proc_20ms(void));

/* Prototypes of local functions */
CODE_FAST(bool MfPsDia_GetFId(uint8 ctNumChips_u8));
CODE_FAST(uint32 MfPsDia_GetDiagFunc(uint8 ctNumChips_u8));
CODE_FAST(uint32 MfPsDia_GetDiagFuncCerr(uint8 ctNumChips_u8));


/* Datensammlung fuer DSM-Fehlerpfade */
typedef struct
{
    const DSM_DFCType   *faultname_ptr;
} MfPsDia_DSMFaultPath_Const_t;


/* Datensammlung fuer Bausteinindividuelle Fehlerzaehler */
typedef struct
{
          uint8         *fault_ctr_pu8;
    const uint32         bitmsk_faultstatus;
} MfPsDiaFaultPathIC_Const_t;

/* Bausteinindividuelle Fehler - z.B. Kommunikationsfehler */
CONST_FAST(static const MfPsDiaFaultPathIC_Const_t MfPsDia_FaultPath_IC[MFPSDIA_CNTFAULTPATH_IC])=
    {
         { &(MfPsDia_ctrErr_SpiInit_u8[0]), (1 << FSCQCV_POS_CE_SPIINIT)}
        ,{ &(MfPsDia_ctrErr_SpiReq_u8[0] ), (1 << FSCQCV_POS_CE_SPIREQ )}
        ,{ &(MfPsDia_ctrErr_SpiTx_u8[0]  ), (1 << FSCQCV_POS_CE_SPITX  )}
    };


/* This construct is used to access the OpenLoad DFCs via array mechanism */
CONST_FAST(static const MfPsDia_DSMFaultPath_Const_t MfPsDia_DFC_OpenLoad[MFPSDIA_NUM])=
{
    {&DFC_MfPsDiaOpenLoad1}
#if (MFPSDIA_NUM > 1)
    ,{&DFC_MfPsDiaOpenLoad2}
#endif
};

/* This construct is used to access the High Side DFCs via array mechanism */
CONST_FAST(static const MfPsDia_DSMFaultPath_Const_t MfPsDia_DFC_ScHiS[MFPSDIA_NUM])=
{
    {&DFC_MfPsDiaScHiS1}
#if (MFPSDIA_NUM > 1)
    ,{&DFC_MfPsDiaScHiS2}
#endif
};

/* This construct is used to access the Low Side DFCs via array mechanism */
CONST_FAST(static const MfPsDia_DSMFaultPath_Const_t MfPsDia_DFC_ScLowS[MFPSDIA_NUM])=
{
    {&DFC_MfPsDiaScLowS1}
#if (MFPSDIA_NUM > 1)
    ,{&DFC_MfPsDiaScLowS2}
#endif
};


/* This construct is used to access the DFCs of Short Circuit */
/* between the High- and Low Side via array mechanism */
CONST_FAST(static const MfPsDia_DSMFaultPath_Const_t MfPsDia_DFC_ScHiSLowS[MFPSDIA_NUM])=
{
    {&DFC_MfPsDiaScHiSLowS1}
#if (MFPSDIA_NUM > 1)
    ,{&DFC_MfPsDiaScHiSLowS2}
#endif
};


/*************************************************************************/
/*  process: MfPsDia_GetFId                                              */
/*  purpose: Get Error of MSV Diagnosis                                  */
/*************************************************************************/
bool MfPsDia_GetFId(uint8 ctNumChips_u8)
{

    bool    temp_return_bool = TRUE;

    switch(ctNumChips_u8)
    {

        #if (MFPSDIA_NUM > 0)
            case 0:
                temp_return_bool = DSM_GetDscPermission(FId_MfPsDia1);
                break;
        #endif

        #if (MFPSDIA_NUM > 1)
            case 1:
                temp_return_bool = DSM_GetDscPermission(FId_MfPsDia2);
                break;
        #endif

        default:
            temp_return_bool = TRUE;
            break;

    }  /*  end of switch(ctNumChips_u8) */

 return(temp_return_bool);

}  /* end of MfPsDia_GetFId */

/*************************************************************************/
/*  process: MfPsDia_GetDiagFunc                                         */
/*  purpose: Get Error of MSV Diagnosis register                         */
/*************************************************************************/
uint32 MfPsDia_GetDiagFunc(uint8 ctNumChips_u8)
{

    uint32    temp_return_u32 = 0;

    switch(ctNumChips_u8)
    {

        #if (MFPSDIA_NUM > 0)
            case 0:
                temp_return_u32 = Fsc_CmplxGetDiagFunc(QCV_0_DIAG);
                break;
        #endif

        #if (MFPSDIA_NUM > 1)
            case 1:
                temp_return_u32 = Fsc_CmplxGetDiagFunc(QCV_1_DIAG);
                break;
        #endif

        default:
            temp_return_u32 = 0;
            break;

    }  /*  end of switch(ctNumChips_u8) */

 return(temp_return_u32);

}  /* end of MfPsDia_GetDiagFunc */


/*************************************************************************/
/*  process: MfPsDia_GetDiagFuncCerr                                     */
/*  purpose: Get Error of QCV_x_CERR Diagnosis register                  */
/*************************************************************************/
uint32 MfPsDia_GetDiagFuncCerr(uint8 ctNumChips_u8)
{

    uint32    temp_return_u32 = 0;

    switch(ctNumChips_u8)
    {

        #if (MFPSDIA_NUM > 0)
            case 0:
                temp_return_u32 = Fsc_CmplxGetDiagFunc(QCV_0_CERR);
                break;
        #endif

        #if (MFPSDIA_NUM > 1)
            case 1:
                temp_return_u32 = Fsc_CmplxGetDiagFunc(QCV_1_CERR);
                break;
        #endif

        default:
            temp_return_u32 = 0;
            break;

    }  /*  end of switch(ctNumChips_u8) */

 return(temp_return_u32);

}  /* end of MfPsDia_GetDiagFuncCerr */

/*************************************************************************/
/*  process: MfPsDia_Proc_Ini                                            */
/*  purpose: Initialisation of MSV Diagnosis driver.                     */
/*************************************************************************/
void MfPsDia_Proc_Ini(void)
{

    mfpsdia_efMsv_u8_msg = 0;           /* Error Flag MSV ; Channel specific */

    /* Initialisation Flexible Stage Controller Clock OK */
    SET_MfPsDia_bstClockOk_msg;

    #if ((SWSVW_IFMBAL_SY > 0)&&(SY_MSVKOMP == 2)&&(MFVLV_NVHTYP_SC > 1))
        DSM_RepSignalQuality((DSQ_MfVlvAcoustEna), DSM_QUAL_ALL_OK);
	#endif
}  /* end of MfPsDia_Proc_Ini */






/*************************************************************************/
/*  process: MfPsDia_Proc_10ms                                           */
/*  purpose: evaluate the diagnosis data and set or reset clock error    */
/*************************************************************************/
void MfPsDia_Proc_10ms(void)
{

    /* Loop Counter for MSVs */
    uint8   ctNumChips_u8;

    /* Loop Counter for Fault Paths */
    uint8 ctFaultPath_u8;

    /* Bit Mask */
    uint32 temp_status_bitmsk_u32;

    /* Array for incrementing chip errors */
    uint8 *MfPsDia_ctrErrTemp;

    /* Diagnosis is only enabled during SY_DRIVE, not in SYC_PREDRIVE or SYC_POSTDRIVE */
    if (SyC_stSub == SYC_DRIVE)
    {
        /* Check all MSVs for errors */
        for (ctNumChips_u8 = 0; ctNumChips_u8 < MFPSDIA_NUM; ctNumChips_u8++ )
        {
            /* Read Common Error Flags from FSC Driver */
            MfPsDia_DiagInfoCerr[ctNumChips_u8] = MfPsDia_GetDiagFuncCerr(ctNumChips_u8);

            /* Check if diagnosis is enabled for this channel */
            if(Bfx_GetBit_u8u8_u8(Mfpsdia_mskCtl_CW,ctNumChips_u8) && (BattU_u >= Mfpsdia_uMin_C) && (BattU_u <= Mfpsdia_uMax_C))
            {
                /***********************************************************/
                /* Check for SPI error                                     */
                /***********************************************************/
                for(ctFaultPath_u8 = 0; ctFaultPath_u8 < MFPSDIA_CNTFAULTPATH_IC; ctFaultPath_u8++)
                {
                    /* Bestimmung der Error-Flag-Bitmaske fuer aktuellen Fehler */
                    temp_status_bitmsk_u32 = MfPsDia_FaultPath_IC[ctFaultPath_u8].bitmsk_faultstatus;

                    /* Wenn Fehler vorhanden ist,... */
                    if((MfPsDia_DiagInfoCerr[ctNumChips_u8] & temp_status_bitmsk_u32) == temp_status_bitmsk_u32)
                    {
                        /* ...dann inkrementiere Fehlerzaehler */
                        /* Here the following error counters are incremented depending on ctFaultPath_u8 */
                        /* MfPsDia_ctrErr_SpiInit_u8[0] and MfPsDia_ctrErr_SpiInit_u8[1] */
                        /* MfPsDia_ctrErr_SpiReq_u8[0]  and MfPsDia_ctrErr_SpiReq_u8[1]  */
                        /* MfPsDia_ctrErr_SpiTx_u8[0]   and MfPsDia_ctrErr_SpiTx_u8[1]   */
                        MfPsDia_ctrErrTemp = MfPsDia_FaultPath_IC[ctFaultPath_u8].fault_ctr_pu8;
                        MfPsDia_ctrErrTemp[ctNumChips_u8] = MfPsDia_ctrErrTemp[ctNumChips_u8] +1;
                    }

                } /* for(ctFaultPath_u8 = 0; ctFaultPath_u8 < MFPSDIA_CNTFAULTPATH_IC; ctFaultPath_u8++) */

                /***********************************************************/
                /* Check for clock error                                   */
                /***********************************************************/

                if ((MfPsDia_DiagInfoCerr[ctNumChips_u8] & MFPSDIA_CERR_LOSSCLK_MSK) == MFPSDIA_CERR_LOSSCLK_MSK)
                {
                    /* Set Error */
                    Bfx_SetBit_u8u8(&MfPsDia_stClockErr, ctNumChips_u8);

                    /* Increment Clock Error Counter */
                    MfPsDia_ctrErr_Clock_u8[ctNumChips_u8]++;
                }
                else
                {
                    /* OK event */
                    Bfx_ClrBit_u8u8(&MfPsDia_stClockErr, ctNumChips_u8);
                }
            }  /* if(Bfx_GetBit_u8u8_u8(Mfpsdia_mskCtl_CW,ctNumChips_u8) && (BattU_u >= Mfpsdia_uMin_C) && (BattU_u <= Mfpsdia_uMax_C)) */
        }  /*  for (ctNumChips_u8 = 0; ctNumChips_u8 < MFPSDIA_NUM; ctNumChips_u8++ ) */

		 #if ((SWSVW_IFMBAL_SY > 0)&&(SY_MSVKOMP == 2)&&(MFVLV_NVHTYP_SC > 1))


	        	 if((1 == MfVlv_ConfAcoustAdpIdc_C) && (GET_MfVD_bSpPrHld))
	        	 {
	        	 	MfVlvAcoustEna =  DSM_QUAL_INVALID;
	        	 }

                else if((2 == MfVlv_ConfAcoustAdpIdc_C) && (GET_MfVlv_bReCurEnbl_msg))
	          	 {
					MfVlvAcoustEna =  DSM_QUAL_INVALID;
	        	 }

	        	 else
	        	 {
            		MfVlvAcoustEna =  DSM_QUAL_ALL_OK;
	        	 }
	        	 DSM_RepSignalQuality((DSQ_MfVlvAcoustEna), (uint)MfVlvAcoustEna);

		 #endif
        /***********************************************************/
        /* Set or Reset clock OK bit                               */
        /***********************************************************/
        if (MfPsDia_stClockErr > 0)
        {
            /* Set Error */
            CLR_MfPsDia_bstClockOk_msg;
        }
        else
        {
            /* OK event */
            SET_MfPsDia_bstClockOk_msg;
        }

    }  /* if (SyC_stSub == SYC_DRIVE)  */
} /* end of MfPsDia_Proc_10ms  */





/*************************************************************************/
/*  process: MfPsDia_Proc_20ms                                           */
/*  purpose: evaluate the diagnosis data of PC900 and set the DFCs       */
/*************************************************************************/
void MfPsDia_Proc_20ms(void)
{

    /* Loop Counter for MSVs */
    uint8   ctNumChips_u8;

    /* Temporary variable for storing return value of DSM_DebRepCheck */
    uint MfPsDia_stDsmDeb=0;

    /* Temporary variable for calling DSM_DebRepCheck with DSM_FAULT_PERCENT_100 */
    uint16 MfPsDia_stOkOpenLoad[MFPSDIA_NUM];
    uint16 MfPsDia_stOkScHiSLowS[MFPSDIA_NUM];
    uint16 MfPsDia_stOkScHiS[MFPSDIA_NUM];
    uint16 MfPsDia_stOkScLowS[MFPSDIA_NUM];

    /* Temporary variable for calling DSM_DebRepCheck with DSM_FAULT_PERCENT_100 */
    uint16 MfPsDia_stDefOpenLoad[MFPSDIA_NUM];
    uint16 MfPsDia_stDefScHiSLowS[MFPSDIA_NUM];
    uint16 MfPsDia_stDefScHiS[MFPSDIA_NUM];
    uint16 MfPsDia_stDefScLowS[MFPSDIA_NUM];


    /* Diagnosis is only enabled during SY_DRIVE, not in SYC_PREDRIVE or SYC_POSTDRIVE */
    if (SyC_stSub == SYC_DRIVE)
    {
        /* Check all MSVs for errors */
        for (ctNumChips_u8 = 0; ctNumChips_u8 < MFPSDIA_NUM; ctNumChips_u8++ )
        {
            /***********************************************************************/
            /* Store Diagnosis Information from FSC Driver in local variable array */
            /***********************************************************************/

            /* Read diagnosis bits of MSV with number ctNumChips_u8 */
            MfPsDia_DiagInfo[ctNumChips_u8] = MfPsDia_GetDiagFunc(ctNumChips_u8);


            /* Check if diagnosis is enabled for this channel */
            if(Bfx_GetBit_u8u8_u8(Mfpsdia_mskCtl_CW,ctNumChips_u8) && (BattU_u >= Mfpsdia_uMin_C) && (BattU_u <= Mfpsdia_uMax_C))
            {
                /* Set ctNumChips_u8 coresponding bit for diagnosis enabled */
                Bfx_SetBit_u8u8(&MfPsDia_stOn, ctNumChips_u8);
            }
            else
            {
                /* Reset ctNumChips_u8 coresponding bit for diagnosis disabled */
                Bfx_ClrBit_u8u8(&MfPsDia_stOn, ctNumChips_u8);
            }

            /* Run diagnosis if it is enabled for this channel */
            if(Bfx_GetBit_u8u8_u8(MfPsDia_stOn, ctNumChips_u8))
            {
                /* initialize temporary variables */
                /* Temporary variable for calling DSM_DebRepCheck with DSM_FAULT_PERCENT_100 */
                MfPsDia_stOkOpenLoad[ctNumChips_u8] = 0;
                MfPsDia_stOkScHiSLowS[ctNumChips_u8] = 0;
                MfPsDia_stOkScHiS[ctNumChips_u8] = 0;
                MfPsDia_stOkScLowS[ctNumChips_u8] = 0;

                /* Temporary variable for calling DSM_DebRepCheck with DSM_FAULT_PERCENT_100 */
                MfPsDia_stDefOpenLoad[ctNumChips_u8] = 0;
                MfPsDia_stDefScHiSLowS[ctNumChips_u8] = 0;
                MfPsDia_stDefScHiS[ctNumChips_u8] = 0;
                MfPsDia_stDefScLowS[ctNumChips_u8] = 0;

                /***********************************************************/
                /* Check for Open Load                                     */
                /***********************************************************/
                if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDOL) == FSC_ST_TSTDOL)
                {
                    if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_FLTOL) == FSC_ST_FLTOL)
                    {
                        /* Set Error */
                        MfPsDia_ctrOlDsmDef[ctNumChips_u8]++;
                        MfPsDia_stDefOpenLoad[ctNumChips_u8] |= 1;
                    }
                    else
                    {
                        /* OK event */
                        MfPsDia_ctrOlDsmOk[ctNumChips_u8]++;
                        MfPsDia_stOkOpenLoad[ctNumChips_u8] |= 1;
                    }
                }  /* if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDOL) == FSC_ST_TSTDOL) */


                /***********************************************************/
                /* Check for Short Circuit between the High- and Low Side  */
                /***********************************************************/
                if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCHSLS) == FSC_ST_TSTDSCHSLS)
                {
                    if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_FLTSCHSLS) == FSC_ST_FLTSCHSLS)
                    {
                        /* Set Error */
                        MfPsDia_ctrScHiSLoSDsmDef[ctNumChips_u8]++;
                        MfPsDia_stDefScHiSLowS[ctNumChips_u8] |= 1;
                    }
                    else
                    {
                        /* OK event */
                        MfPsDia_ctrScHiSLoSDsmOk[ctNumChips_u8]++;
                        MfPsDia_stOkScHiSLowS[ctNumChips_u8] |= 1;
                    }
                }  /* if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCHSLS) == FSC_ST_TSTDSCHSLS) */


                /***********************************************************/
                /* Check for Short Circuit Battery High Side               */
                /***********************************************************/
                if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCBATHS) == FSC_ST_TSTDSCBATHS)
                {
                    if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_FLTSCBATHS) == FSC_ST_FLTSCBATHS)
                    {
                        /* Set Error */
                        MfPsDia_ctrScBatHiSDsmDef[ctNumChips_u8]++;
                        MfPsDia_stDefScHiS[ctNumChips_u8] |= 1;
                    }
                    else
                    {
                        /* OK event */
                        MfPsDia_ctrScBatHiSDsmOk[ctNumChips_u8]++;
                        MfPsDia_stOkScHiS[ctNumChips_u8] |= 1;
                    }
                }  /* if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCBATHS) == FSC_ST_TSTDSCBATHS) */


                /***********************************************************/
                /* Check for Short Circuit Battery Bank Side               */
                /***********************************************************/
                if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCBATBANK) == FSC_ST_TSTDSCBATBANK)
                {
                    if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_FLTSCBATBANK) == FSC_ST_FLTSCBATBANK)
                    {
                        /* Set Error */
                        MfPsDia_ctrScBatBankDsmDef[ctNumChips_u8]++;
                        MfPsDia_stDefScHiS[ctNumChips_u8] |= 1;
                    }
                }  /* if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCBATBANK) == FSC_ST_TSTDSCBATBANK) */


                /***********************************************************/
                /* Check for Short Circuit Ground High Side                */
                /***********************************************************/
                if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCGNDHS) == FSC_ST_TSTDSCGNDHS)
                {
                    if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_FLTSCGNDHS) == FSC_ST_FLTSCGNDHS)
                    {
                        /* Set Error */
                        MfPsDia_ctrScGndHiSDsmDef[ctNumChips_u8]++;
                        MfPsDia_stDefScHiS[ctNumChips_u8] |= 1;
                    }
                    else
                    {
                        /* OK event */
                        MfPsDia_ctrScGndHiSDsmOk[ctNumChips_u8]++;
                        MfPsDia_stOkScHiS[ctNumChips_u8] |= 1;
                    }
                }  /* if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCGNDHS) == FSC_ST_TSTDSCGNDHS) */


                /***********************************************************/
                /* Check for Short Circuit Ground Bank Side                */
                /***********************************************************/
                if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCGNDBANK) == FSC_ST_TSTDSCGNDBANK)
                {
                    if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_FLTSCGNDBANK) == FSC_ST_FLTSCGNDBANK)
                    {
                        /* Set Error */
                        MfPsDia_ctrScGndBankDsmDef[ctNumChips_u8]++;
                        MfPsDia_stDefScHiS[ctNumChips_u8] |= 1;
                    }
                }  /* if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCGNDBANK) == FSC_ST_TSTDSCGNDBANK) */


                /***********************************************************/
                /* Check for Short Circuit Battery Low Side                */
                /***********************************************************/
                if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCBATLS) == FSC_ST_TSTDSCBATLS)
                {
                    if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_FLTSCBATLS) == FSC_ST_FLTSCBATLS)
                    {
                        /* Set Error */
                        MfPsDia_ctrScBatLoSDsmDef[ctNumChips_u8]++;
                        MfPsDia_stDefScLowS[ctNumChips_u8] |= 1;
                    }
                    else
                    {
                        /* OK event */
                        MfPsDia_ctrScBatLoSDsmOk[ctNumChips_u8]++;
                        MfPsDia_stOkScLowS[ctNumChips_u8] |= 1;
                    }
                }  /* if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCBATLS) == FSC_ST_TSTDSCBATLS) */


                /***********************************************************/
                /* Check for Short Circuit Ground Low Side                 */
                /***********************************************************/
                if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCGNDLS) == FSC_ST_TSTDSCGNDLS)
                {
                    if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_FLTSCGNDLS) == FSC_ST_FLTSCGNDLS)
                    {
                        /* Set Error */
                        MfPsDia_ctrScGndLoSDsmDef[ctNumChips_u8]++;
                        MfPsDia_stDefScLowS[ctNumChips_u8] |= 1;
                    }
                    else
                    {
                        /* OK event */
                        MfPsDia_ctrScGndLoSDsmOk[ctNumChips_u8]++;
                        MfPsDia_stOkScLowS[ctNumChips_u8] |= 1;
                    }
                }   /* if ((MfPsDia_DiagInfo[ctNumChips_u8] & FSC_ST_TSTDSCGNDLS) == FSC_ST_TSTDSCGNDLS) */

                /* Call DSM_DebRepCheck for reporting to the DSM */
                if(MfPsDia_stDefOpenLoad[ctNumChips_u8]==1)
                {
                    MfPsDia_stDsmDeb = \
                      DSM_DebRepCheck((*MfPsDia_DFC_OpenLoad[ctNumChips_u8].faultname_ptr), DSM_FAULT_PERCENT_100, DSM_TST_NOT_READY,0);
                }
                else
                {
                    if (MfPsDia_stOkOpenLoad[ctNumChips_u8]==1)
                    {
                        MfPsDia_stDsmDeb = \
                          DSM_DebRepCheck((*MfPsDia_DFC_OpenLoad[ctNumChips_u8].faultname_ptr), DSM_FAULT_PERCENT_00, DSM_TST_NOT_READY,0);
                    }
                }  /* if(MfPsDia_stDefOpenLoad[ctNumChips_u8]==1) */

                if(MfPsDia_stDefScHiSLowS[ctNumChips_u8]==1)
                {
                    MfPsDia_stDsmDeb = \
                      DSM_DebRepCheck((*MfPsDia_DFC_ScHiSLowS[ctNumChips_u8].faultname_ptr), DSM_FAULT_PERCENT_100, DSM_TST_NOT_READY,0);
                }
                else
                {
                    if (MfPsDia_stOkScHiSLowS[ctNumChips_u8]==1)
                    {
                        MfPsDia_stDsmDeb = \
                          DSM_DebRepCheck((*MfPsDia_DFC_ScHiSLowS[ctNumChips_u8].faultname_ptr), DSM_FAULT_PERCENT_00, DSM_TST_NOT_READY,0);
                    }
                }  /* if(MfPsDia_stDefScHiSLowS[ctNumChips_u8]==1) */

                if(MfPsDia_stDefScHiS[ctNumChips_u8]==1)
                {
                    MfPsDia_stDsmDeb = \
                      DSM_DebRepCheck((*MfPsDia_DFC_ScHiS[ctNumChips_u8].faultname_ptr), DSM_FAULT_PERCENT_100, DSM_TST_NOT_READY,0);
                }
                else
                {
                    if (MfPsDia_stOkScHiS[ctNumChips_u8]==1)
                    {
                        MfPsDia_stDsmDeb = \
                          DSM_DebRepCheck((*MfPsDia_DFC_ScHiS[ctNumChips_u8].faultname_ptr), DSM_FAULT_PERCENT_00, DSM_TST_NOT_READY,0);
                    }
                }  /* if(MfPsDia_stDefScHiS[ctNumChips_u8]==1) */

                if(MfPsDia_stDefScLowS[ctNumChips_u8]==1)
                {
                    MfPsDia_stDsmDeb = \
                      DSM_DebRepCheck((*MfPsDia_DFC_ScLowS[ctNumChips_u8].faultname_ptr), DSM_FAULT_PERCENT_100, DSM_TST_NOT_READY,0);
                }
                else
                {
                    if (MfPsDia_stOkScLowS[ctNumChips_u8]==1)
                    {
                        MfPsDia_stDsmDeb = \
                          DSM_DebRepCheck((*MfPsDia_DFC_ScLowS[ctNumChips_u8].faultname_ptr), DSM_FAULT_PERCENT_00, DSM_TST_NOT_READY,0);
                    }
                }  /* if(MfPsDia_stDefScLowS[ctNumChips_u8]==1) */

            }  /* if(Bfx_GetBit_u8u8_u8(MfPsDia_stOn, ctNumChips_u8)) */

            /***********************************************************/
            /* Calculate Error Bits for each MSV                       */
            /***********************************************************/

            /* Is a debounced error in DSM existing. TRUE means NoError, FALSE means Error */
            MfPsDia_DiagFId[ctNumChips_u8] = MfPsDia_GetFId(ctNumChips_u8);

            /* Check if healing is enabled */
            if(Bfx_GetBit_u8u8_u8(Mfpsdia_mskCtl_CW,4))
            {
                /* Bit0 represents first MSV */
                /* Bit1 represents second MSV */
                /* coresponding Bit will be set, if a debounced error in DSM is existing */
                Bfx_PutBit_u8u8u8(&mfpsdia_efMsv_u8_msg, ctNumChips_u8, !MfPsDia_DiagFId[ctNumChips_u8]);
            }   /* if(Bfx_GetBit_u8u8_u8(Mfpsdia_mskCtl_CW,4)) */
        }  /* end of for (ctNumChips_u8  */
    }  /* if (SyC_stSub == SYC_DRIVE)  */

    /* DSM_DebRepCheck has a return value but we need not to process it */
    /* Therefore MfPsDia_stDsmDeb is a unused parameter */
    PARAM_UNUSED(MfPsDia_stDsmDeb);

} /* end of MfPsDia_Proc_20ms  */
