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

#ifndef _SIGNALS_PROT_H
#define _SIGNALS_PROT_H


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define SIGNALS_DEFAULT_RETURN_LENGTH 4

/* For this to work, prot.h should always be included after dat.h! */


/**
 ***************************************************************************************************
 * Returns whether a given conversion index refers to a non- applicable or an aplicable conversion.
 *
 * Returns whether a given conversion index refers to a non- applicable or an aplicable conversion.
 *
 * \param    CnvIdx      Conversion formula index
 * \return   returns a boolean value
 * \retval   TRUE - Yes, the conversion is non- applicable
 * \retval   FALSE - No, the conversion is applicable
 ***************************************************************************************************
 */
#define Signals_IsCnvNonAppl(CnvIdx) (((CnvIdx) <= SIGNALS_MAXCNVIDXNONAPPL) ? (TRUE) : (FALSE))

/**
 ***************************************************************************************************
 * Returns the startposition of a binary conversion formula.
 * Returns the startposition of a binary conversion formula
 * \param   CnvForm     (Value) of the conversion formula
 * \return  Returns the startbit
 ***************************************************************************************************
 */
#define Signals_GetStrtPosByCnvForm(CnvForm)  ((uint8)((CnvForm) >> SIGNALS_STRTPOS_OFFSET))

/**
 ***************************************************************************************************
 * Returns the bitlength of a binary conversion formula.
 * Returns the bitlength of a binary conversion formula
 * \param   CnvForm     (Value) of the conversion formula
 * \return  Returns the length in bits
 ***************************************************************************************************
 */
#define Signals_GetBitLngthByCnvForm(CnvForm) ((uint8)((CnvForm) & SIGNALS_BITLNGTH_MASK))

/** Type for the different types of arrays                                                        */
typedef enum
{
    SIGNALS_ARRAY,
    SIGNALS_NOARRAY
}Signals_Type_Arr_t;

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


typedef enum
{
    Signals_Class_Std,
    Signals_Class_MCSP,
    Signals_Class_Virtual,
	Signals_Class_AdvVirtual,
	Signals_Class_Array,
	Signals_Class_FId,
    Signals_Class_Invalid
}Signals_SignalClass_t;

/**Structure for saving array signal information                                                  */

typedef struct
{
  Signals_Type_Arr_t    type;                           /**ARRAY*/
  Signals_SigType_t     SigType;                        /**datatype of the ARRAY*/
  uint16                length_arr;
}Signals_SigArrStructure_t;
/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Pragmas for structures
 ***************************************************************************************************
 */
__PRAGMA_USE__signals__50ms_1s__constant__s32__START
    extern const Signals_SigArrStructure_t Signals_SigArrStructure[];
__PRAGMA_USE__signals__50ms_1s__constant__s32__END
/*
 ***************************************************************************************************
 * Pragmas for functions in normal speed
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__signals__NormalSpeed__START
    sint32  Signals_GetIntFromAdr(void* Msg_ad, Signals_SigType_t SigType);
    sint64  Signals_GetIntFromAdr_s64(const void* Msg_ad, Signals_SigType_t SigType);

    uint32 Signals_CnvFromIntBin(sint32 Val,uint8 StrtPos, uint8 BitLngth);

    uint32 Signals_CnvFromInt_s64(sint64 Val, Signals_Num_t SigNum, Signals_NormType_t Norm, uint8 Lim);
    uint32 Signals_CnvFromIntLin(sint32 Val, sint32 Fac, sint16 Ofs, uint8 Norm, uint8 Lim);
    uint32 Signals_CnvFromIntLin_s64(sint64 Val, sint32 Fac, sint16 Ofs, uint8 Norm, uint8 Lim);
    uint32 Signals_CnvFromIntLinSign(sint32 Val, sint32 Fac, sint16 Ofs, uint8 Norm, uint8 Lim);
    uint32 Signals_CnvFromIntLinSign_s64(sint64 Val, sint32 Fac, sint16 Ofs, uint8 Norm, uint8 Lim);

    uint32 Signals_GetBit(Signals_Num_t SigNum);


    sint32 Signals_CnvToIntBin(sint32 Val,uint8 StrtPos, uint8 BitLngth);
    sint32 Signals_CnvToIntLin(sint32 Val, Signals_Num_t SigNum_t, sint32 Fac, sint16 Ofs, uint8 Norm);


    void Signals_GetConvApplLin(Signals_CnvIdx_t CnvIdx, Signals_CnvFormLin_t* CnvForm);
    void Signals_GetConvApplBin(Signals_CnvIdx_t CnvIdx, Signals_CnvFormBin_t* CnvForm);


    Signals_SignalClass_t Signals_GetSignalClass(Signals_Num_t SigNumInt);

	real32 Signals_CnvFromInt_f32(real32 Val, Signals_Num_t SigNum, Signals_NormType_t Norm);
	uint32 Signals_LimExtVal(sint64 Val, uint8 Lim, bool SignSupp);

__PRAGMA_USE__CODE__signals__NormalSpeed__END

#endif /* _SIGNALS_PROT_H */
