
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"
#include "signals_inf.h"
#include "signals_auto_confpriv.h"
#include "dsm.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/**Default signal which doesn't contain anything...                                              */
sint32 Signals_Default = 0;

/**Message for fill Signals...                                                                   */
uint8 Signals_FillSigMess_u8 = 0;

/**Message for Non Zero fill Signals...                                                          */
uint32 Signals_FillSigNonZero_u32 = 0xFFFFFFFF;

/**Return value if a float-signal is not supported                                               */
#if (SIGNALS_FLOAT_SUPPORTED == 1) 
const real32 Signals_floatSigNotSupported = 0.0f;
#endif

/**Return value if a signal is not supported                                                     */
const uint32 Signals_SigNotSupported = 0;



/**
    Data table that contains  signals data whose DIA and CAN are same.
    This data table contains all information that Signals need to work
    with.
    Structure of the table entries:
    - Pointer to ECU label
    - Index of used conversion formula
    - Bit coded databytes
      Bit 7 : Support for signed integers
      Bit 6 : Float or Integer
      Bit 0 - 5 : Signal Length
	- Internal data type of this signal
*/
const Signals_SigStructure_DSC_t Signals_Num_DSC_tab[101] = 
{
	//  Pointer to message,              CnvIdx, Ext Type, Int Type,      
    { &Signals_Default,                { 3 },  { 0x0 },  SIGNALS_SINT32 },
    { &APP1_uRaw,                      { 3 },  { 0x90 }, SIGNALS_SINT16 },
    { &APP_rUnFlt,                     { 1 },  { 0x8 },  SIGNALS_SINT16 },
    { &rlabs_w_msg,                    { 2 },  { 0x8 },  SIGNALS_UINT16 },
    { &BattU_uRaw,                     { 3 },  { 0x90 }, SIGNALS_SINT16 },
    { &BrkP_uRaw,                      { 3 },  { 0x90 }, SIGNALS_SINT16 },
    { &DFES_numDFC[0],                 { 0 },  { 0x10 }, SIGNALS_UINT16 },
	{ &DFES_stChk[0],                  { 0 },  { 0x8 },  SIGNALS_UINT8			},
    { &EngDa_tEng,                     { 3 },  { 0x90 }, SIGNALS_SINT16 },
    { &EnvT_uRaw,                      { 3 },  { 0x90 }, SIGNALS_SINT16 },
    { &EpmCaS_phiDiffCal2AdapEqAvg[0], { 4 },  { 0x10 }, SIGNALS_SINT16 },
    { &EpmCaS_phiOfsCorr[0],           { 4 },  { 0x10 }, SIGNALS_SINT16 },
    { &Epm_nEngRaw,                    { 5 },  { 0x10 }, SIGNALS_SINT16 },
    { &Epm_nEng,                       { 5 },  { 0x10 }, SIGNALS_SINT16 },
    { &Epm_nEng,                       { 3 },  { 0x90 }, SIGNALS_SINT16 },
	{ &Epm_stOpMode,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &Epm_stSync,                     { 3 },  { 0x8 },  SIGNALS_UINT8			},
    { &Epm_tiSegRaw_mp,                { 3 },  { 0xA0 }, SIGNALS_SINT32 },
    { &Epm_tiSpd2Zero,                 { 3 },  { 0x10 }, SIGNALS_UINT16 },
    { &OilP_p,                         { 3 },  { 0x90 }, SIGNALS_SINT16 },
    { &DSMRdy_xPId1,                   { 21 }, { 0x20 }, SIGNALS_UINT32 },
	{ &flglrs_msg,                     { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &flglrs2_msg,                    { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &rml_msg,                        { 6 },  { 0x8 },  SIGNALS_UINT8			},
    { &CEngDsT_tSnsrTstr,              { 7 },  { 0x8 },  SIGNALS_SINT16 },
    { &frm_w_msg,                      { 8 },  { 0x8 },  SIGNALS_UINT16 },
    { &longft1_w_msg,                  { 9 },  { 0x8 },  SIGNALS_UINT16 },
    { &VehV_vSensOBD,                  { 10 }, { 0x8 },  SIGNALS_SINT16 },
	{ &Ign_ia_cyl1,                    { 11 }, { 0x8 },  SIGNALS_SINT8			},
    { &IntkAirT_tSnsrTstr,             { 7 },  { 0x8 },  SIGNALS_SINT16 },
    { &PIntkVUs_pRawObd,               { 12 }, { 0x8 },  SIGNALS_UINT16 },
	{ &ThrVlv_ratActSens1AbsltB1_u8,   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &ExhCo_Idx1d,                    { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &HEGO_uS2B1Tstr,                 { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &TWCC_PIDPriB1,                  { 13 }, { 0x8 },  SIGNALS_SINT8			},
    { &CoEng_tiNormalOBD,              { 3 },  { 0x10 }, SIGNALS_UINT32 },
    { &DSMDur_ctPID21h,                { 10 }, { 0x10 }, SIGNALS_UINT32 },
    { &tatesoll_w_msg,                 { 9 },  { 0x8 },  SIGNALS_UINT16 },
	{ &DSMAUX_ctWUC,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
    { &DSMDur_ctPID31h,                { 10 }, { 0x10 }, SIGNALS_UINT32 },
    { &PEnv_pRaw,                      { 8 },  { 0x8 },  SIGNALS_UINT16 },
    { &UEGO_ratLamSrv1S1B1,            { 14 }, { 0x10 }, SIGNALS_UINT16 },
    { &UEGO_iIPmpSrv1S1B1,             { 15 }, { 0x10 }, SIGNALS_SINT16 },
    { &ExhMod_tCat1B1,                 { 16 }, { 0x10 }, SIGNALS_SINT16 },
    { &DSMRdy_xPId41,                  { 21 }, { 0x20 }, SIGNALS_UINT32 },
    { &BattU_uPID42,                   { 3 },  { 0x10 }, SIGNALS_UINT16 },
    { &rlabs_w_msg,                    { 17 }, { 0x10 }, SIGNALS_UINT16 },
    { &lamsobd_w_msg,                  { 18 }, { 0x10 }, SIGNALS_UINT16 },
	{ &ThrVlv_ratActSens1RelB1_u8,     { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &EnvT_tSigVal,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &ThrVlv_ratActSens2AbsltB1_u8,   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &s1fl2p49_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &s1fl2p4a_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &PID51_stFuTyp,                  { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &alchpct_msg,                    { 6 },  { 0x8 },  SIGNALS_UINT8			},
    { &s1ltsft_w,                      { 19 }, { 0x8 },  SIGNALS_SINT16 },
	{ &bpcs2sva_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
    { &bpcs2svbc_w_msg,                { 20 }, { 0x10 }, SIGNALS_UINT16 },
    { &bpcs2svde_w_msg,                { 20 }, { 0x10 }, SIGNALS_UINT16 },
    { &bpcs2svfg_w_msg,                { 20 }, { 0x10 }, SIGNALS_UINT16 },
    { &bpcs2svhi_w_msg,                { 20 }, { 0x10 }, SIGNALS_UINT16 },
	{ &bpcs2svj_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &tcas2sva_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &tcas2svb_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &tcas2svc_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
    { &tcas2svde_w_msg,                { 3 },  { 0x10 }, SIGNALS_UINT16 },
    { &tcas2svfg_w_msg,                { 3 },  { 0x10 }, SIGNALS_UINT16 },
	{ &tcbs2sva_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &tcbs2svb_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &tcbs2svc_msg,                   { 3 },  { 0x8 },  SIGNALS_UINT8			},
    { &tcbs2svde_w_msg,                { 3 },  { 0x10 }, SIGNALS_UINT16 },
    { &tcbs2svfg_w_msg,                { 3 },  { 0x10 }, SIGNALS_UINT16 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x1 },  SIGNALS_UINT32 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x8 },  SIGNALS_UINT32 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x2 },  SIGNALS_UINT32 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x10 }, SIGNALS_UINT32 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x3 },  SIGNALS_UINT32 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x4 },  SIGNALS_UINT32 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x20 }, SIGNALS_UINT32 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x5 },  SIGNALS_UINT32 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x6 },  SIGNALS_UINT32 },
    { &Signals_FillSigNonZero_u32,     { 3 },  { 0x7 },  SIGNALS_UINT32 },
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x1 },  SIGNALS_UINT8			},
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x8 },  SIGNALS_UINT8			},
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x2 },  SIGNALS_UINT8			},
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x10 }, SIGNALS_UINT8			},
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x3 },  SIGNALS_UINT8			},
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x4 },  SIGNALS_UINT8			},
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x20 }, SIGNALS_UINT8			},
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x5 },  SIGNALS_UINT8			},
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x6 },  SIGNALS_UINT8			},
	{ &Signals_FillSigMess_u8,         { 3 },  { 0x7 },  SIGNALS_UINT8			},
	{ &SyC_stPostDrv,                  { 0 },  { 0x8 },  SIGNALS_UINT8			},
	{ &SyC_stPreDrv,                   { 0 },  { 0x8 },  SIGNALS_UINT8			},
	{ &SyC_stSub,                      { 0 },  { 0x8 },  SIGNALS_UINT8			},
    { &SyC_tiBoot_mp,                  { 3 },  { 0x20 }, SIGNALS_UINT32 },
    { &SyC_tiDrv,                      { 3 },  { 0x20 }, SIGNALS_UINT32 },
    { &SyC_tiIniEnd_mp,                { 3 },  { 0x10 }, SIGNALS_UINT16 },
    { &SyC_tiPreDrv,                   { 3 },  { 0x20 }, SIGNALS_UINT32 },
    { &TECU_t,                         { 3 },  { 0x90 }, SIGNALS_SINT16 },
	{ &vfzg,                           { 3 },  { 0x8 },  SIGNALS_UINT8			}
};



/**
    Data table that contains  signals data whose DIA and CAN are not same.
    This data table contains all information that Signals need to work
    with.
    Structure of the table entries:
    - Pointer to ECU label
    - Index of used conversion formula for DIA,CAN
    - Bit coded databytes for DIA,CAN
      Bit 7 : Support for signed integers
      Bit 6 : Float or Integer
      Bit 0 - 5 : Signal Length
	- Internal data type of this signal
*/
/** There are no Signals having Different DIA and CAN configuration              */

/**
	Data table that contains all fid signals data
	Structure of the table entries :
	-FIds associated to Signals
*/
/*There are no array type signals configured*/
const Signals_FIdType_t Signals_Fid_tab[] = 
{
	{ NULL }
};


/**
    Data table that contains all configured array signal data.
*/
/*There are no array type signals configured*/
const Signals_SigArrStructure_t Signals_SigArrStructure[] = 
{
	{ SIGNALS_NOARRAY,0,0 }
};


/**
    Data table that contains all configured bit combiner signal data.
*/
const Signals_BitCombine_Struct_t Signals_BitCombine_tab[1] = 
{
    0 /* Default entry for not having any bit combiner Signals at all */
};



/** Data table for virtual signals                                                                */
/**Data table for Normal Virtual signals                                                         */
const Signals_VirtFct_t Signals_VirtFct_CA[]=
{
    { &bitfield_1003_func, 2147483647, 8 }
};


/**Data table for Advanced Virtual signals                                                       */
const Signals_VirtFctAdv_t Signals_VirtFctAdv_CA[]=
{
    {NULL, 0}
};


/** Table containing external limits of the Signals                                               */


/** Table containing parameters for unit conversion                                               */

/**
    Data table that contains all used linear conversion formulae.
    Structure of the table entries:
    - Multiple factor value
    - Offset value
    - Normalization value for factor(resolution)
*/
const Signals_CnvFormLin_t Signals_CnvTabLin[21] = 
{
	//  Factor, Offset, Quantisation 
	{ 1,      0,      0			},
	{ 255,    0,      13			},
	{ 245,    0,      15			},
	{ 4096,   0,      12			},
	{ 32768,  32767,  15			},
	{ 8192,   0,      12			},
	{ 4080,   0,      12			},
	{ 3277,   -233,   15			},
	{ 16,     0,      12			},
	{ 128,    0,      15			},
	{ 328,    0,      15			},
	{ 6144,   128,    12			},
	{ 32,     0,      12			},
	{ 4096,   128,    12			},
	{ 262271, 0,      15			},
	{ 8389,   32767,  15			},
	{ 4096,   -2332,  12			},
	{ 1958,   0,      15			},
	{ 262144, 0,      15			},
	{ 16,     128,    12			},
	{ 1024,   0,      12			}
};



/**
    Data table that contains all used floating linear conversion formulae.
    Structure of the table entries:
    - Multiple factor value
    - Offset value
*/
/**
    Linear conversion table. Here you can find all linear conversion formulas that are used.
*/


/**
  Data table that contains all used binary conversion formulae.
  Structure of the table entries:
  - Startposition shifted by 7 + Length of bitfield
*/
const Signals_CnvFormBin_t Signals_CnvTabBin[1] = 
{
    (0 << 7 ) + 32,
};




/*
 ***************************************************************************************************
 * Access functions for linear and binary applicable conversion formulae
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Returns an applicable linear conversion formula.
 *
 * Returns an applicable linear conversion formula.
 *
 * \param       CnvIdx  Index of the conversion formula
 * \return      Returns the conversion formula as a structure
 ***************************************************************************************************
 */
void Signals_GetConvApplLin(Signals_CnvIdx_t CnvIdx, Signals_CnvFormLin_t* CnvForm)
{
    PARAM_UNUSED(CnvIdx);
    /*No valid conversion index was given, therefore set the conversion values to default: 0*/
    CnvForm->Fac  = 0;
    CnvForm->Ofs  = 0;
    CnvForm->Norm = 0;
}

/**
 ***************************************************************************************************
 * Returns an applicable binary conversion formula.
 *
 * Returns an applicable binary conversion formula.
 *
 * \param       CnvIdx  Index of the conversion formula
 * \return      Returns the conversion formula
 ***************************************************************************************************
 */
void Signals_GetConvApplBin(Signals_CnvIdx_t CnvIdx, Signals_CnvFormBin_t* CnvForm)
{
    PARAM_UNUSED(CnvIdx);
    *CnvForm = 0;

}


/*
 ***************************************************************************************************
 * Access functions for Bit Combiner Signals
 ***************************************************************************************************
 */
uint32 Signals_GetBitComb(Signals_Num_t SigNum_u16)
{
/*There are no bit combiner signals configured*/
PARAM_UNUSED(SigNum_u16);
return Signals_SigNotSupported;
}

/*
 ***************************************************************************************************
 * Access functions for arrays,curves and maps
 *
 * call back function to read curve,map and array
 * \param    SigNum             Signal number
 * \param    sizeinbytes        size of the destination buffer in bytes
 * \param    dest_arr           pointer to the destination buffer
 * \return  SIGNALS_GET_I_SUCCEEDED_E            Reading the array/curve/map is successful
 *          SIGNALS_GET_E_ERROR_E  size of the buffer provided is insufficient
 ***************************************************************************************************
 */
uint8 Signals_Callback_ArrMapCur(Signals_Num_t SigNum, uint16 sizeinbytes, uint8 *dest_arr)
{
/*There are no array signals configured*/
uint8 retVal_u8;
PARAM_UNUSED(SigNum);
PARAM_UNUSED(sizeinbytes);
PARAM_UNUSED(dest_arr);
retVal_u8 = SIGNALS_GET_E_ERROR_E;
return(retVal_u8);
}


/*
 ***************************************************************************************************
 * Access function to read array
 *
 * \param   base_arr            pointer to the base array
 * \param   dest_arr            pointer to the destination buffer
 * \param   sizeinbytes         number of bytes of the destination buffer
 * \param   datatype_size       number of bytes occupied by a single element of the base array
 * \param   len                 number of elements of the array that has to be read
 * \return  SIGNALS_GET_I_SUCCEEDED_E            Reading the array is successful
 *          SIGNALS_GET_E_ERROR_E  size of the buffer provided is insufficient
 ***************************************************************************************************
 */
/*There are no array signals configured
*/
/*
 ***************************************************************************************************
 * Access functions for Bit Signals
 ***************************************************************************************************
 */
/*There are no bit type signals configured.*/
/*
 ***************************************************************************************************
 * Data functions for DIDs
 ***************************************************************************************************
 */
/*DID Support from Signals is not enabled in the project
*/
