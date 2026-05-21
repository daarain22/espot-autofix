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

#ifndef _SIGNALS_PUB_H
#define _SIGNALS_PUB_H

/**
 ***************************************************************************************************
 * moduledescription
 *                      Module Signals - Offers access to ECU labels
 *
 * scope                API
 ***************************************************************************************************
 */

#ifndef _LIBRARYABILITY_H
#include "signals_auto_conf.h"
/* _LIBRARYABILITY_H */
#endif /* _LIBRARYABILITY_H */
#include "dsm.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define SIGNALS_DFLVAL 0L                   /**< Default return value if something
                                                 (whatever that might be...) goes wrong           */

#define SIGNALS_STRTPOS_OFFSET      7       /**< Offset of start position value in bitfield
                                                 conversion formula                               */
#define SIGNALS_BITLNGTH_MASK       0x3F    /**< Mask for reading the bitfield length             */
#define SIGNALS_SUPPSIGNVALS_MASK   0x80    /**< Mask for reading the support signed values bit   */

/** Sig type definitions                                                                          */
#define SIGNALS_UINT8               0   /**< uint8    is internally stored with index 0           */
#define SIGNALS_UINT16              1   /**< uint16   is internally stored with index 1           */
#define SIGNALS_UINT32              2   /**< uint32   is internally stored with index 2           */
#define SIGNALS_BOOL       SIGNALS_UINT8/**< bool     is internally stored with index 0           */
#define SIGNALS_SINT8               3   /**< sint8    is internally stored with index 3           */
#define SIGNALS_SINT16              4   /**< sint16   is internally stored with index 4           */
#define SIGNALS_SINT32              5   /**< sint32   is internally stored with index 5           */
#define SIGNALS_BIT                 6   /**< bit      is internally stored with index 6           */
#define SIGNALS_FREE_APPLICABLE_TYP 7   /**< freeappl is internally stored with index 7           */
#define SIGNALS_REAL32              8   /**< real32   is internally stored with index 8           */

#define SIGNALS_FID_SIGNAL_MAX_LENGTH 8 /*Length of FId signal is always 8*/
#define SIGNALS_FID_PRMS_ST_MASK      5 /*This is to ensure the FId permission status is in 6th bit*/

/* Bit coded datatypes */
/* Bit 7 : Support for signed integers
   Bit 6 : Float or Integer
   Bit 0 - 5 : Signal Length*/

#define SIGNALS_EXT_REAL32  0xE0




/**
 ***************************************************************************************************
 * Returns whether this signal supports signed values.
 * Returns whether this signal supports signed values. This is the public interface that does also
 * check if the given signal number is valid.
 *
 * \param       SigNum  Number of signal
 * \return      Returns whether this signal supports signed values
 * \retval      TRUE    Signal supports signed values
 * \retval      FALSE   Signal doesn't support signed values
 ***************************************************************************************************
 */
#define Signals_SuppSignVals(SigNum) (  \
                                        (Signals_SigNumStd(SigNum) == FALSE) ? (FALSE) : \
                                        (Signals_SuppSignVals_Int(SigNum)) \
                                     )

/**
 ***************************************************************************************************
 * Returns whether this signal supports signed values.
 * Returns whether this signal supports signed values. This is the internal function that does not
 * check whether the given signal number is valid as this is done by the calling function already.
 * If the signal is in the structure Signals_Num_DNSC_tab then the new index is calculated by
 * calculating the difference in offsets of SIGNALS_MAXUSEDSIGNUM_DSC and the passed signal number.
 *
 * \param       SigNum  Number of signal
 * \return      Returns whether this signal supports signed values
 * \retval      TRUE    Signal supports signed values
 * \retval      FALSE   Signal doesn't support signed values
 ***************************************************************************************************
 */
#if (SIGNALS_IS_DSC == 1)
    #define Signals_SuppSignVals_Int(SigNum) (  \
        ((Signals_Num_DSC_tab[(SigNum)].LimVal[0] & SIGNALS_SUPPSIGNVALS_MASK) == 0x80) ? (TRUE) : (FALSE) \
                                         )
#else
     #define Signals_SuppSignVals_Int(SigNum) (  \
        ((SigNum) > SIGNALS_MAXUSEDSIGNUM_DSC) ? (((Signals_Num_DNSC_tab[((SigNum) - SIGNALS_MAXUSEDSIGNUM_DSC - 1)].LimVal[0] & SIGNALS_SUPPSIGNVALS_MASK) == 0x80) ? (TRUE) : (FALSE)) : \
                (((Signals_Num_DSC_tab[(SigNum)].LimVal[0] & SIGNALS_SUPPSIGNVALS_MASK) == 0x80) ? (TRUE) : (FALSE)) \
)
#endif

/**
 ***************************************************************************************************
 * Gets the address of the ECU label.
 *
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 * If the signal is in the structure Signals_Num_DNSC_tab then the new index is calculated by
 * calculating the difference in offsets of SIGNALS_MAXUSEDSIGNUM_DSC and the passed signal number
 *
 * \param       SigNum  Number of signal
 * \return      Returns the pointer to the ECU label
 ***************************************************************************************************
 */
#if (SIGNALS_IS_DSC == 1)
    #define Signals_GetMsgPtr(SigNum) (Signals_Num_DSC_tab[(SigNum)].Msg_ad)
#else
    #define Signals_GetMsgPtr(SigNum) ( \
            ((SigNum) > SIGNALS_MAXUSEDSIGNUM_DSC) ? (Signals_Num_DNSC_tab[((SigNum) - SIGNALS_MAXUSEDSIGNUM_DSC - 1)].Msg_ad) : \
                (Signals_Num_DSC_tab[(SigNum)].Msg_ad) \
                )
#endif

/**
 ***************************************************************************************************
 * Gets the signal type from a signalnumber.
 *
 * Reads the data type of the internal variable of a signal.
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 * If the signal is in the structure Signals_Num_DNSC_tab then the new index is calculated by
 * calculating the difference in offsets of SIGNALS_MAXUSEDSIGNUM_DSC and the passed signal number.
 *
 * \param       SigNum  Number of signal
 * \return      Returns the definiton of the data type
 ***************************************************************************************************
 */
#if (SIGNALS_IS_DSC == 1)
    #define Signals_GetType(SigNum)     (Signals_Num_DSC_tab[(SigNum)].SigType)
#else
    #define Signals_GetType(SigNum) ( \
            ((SigNum) > SIGNALS_MAXUSEDSIGNUM_DSC) ? (Signals_Num_DNSC_tab[((SigNum) - SIGNALS_MAXUSEDSIGNUM_DSC - 1)].SigType) : \
                (Signals_Num_DSC_tab[(SigNum)].SigType) \
                )
#endif

/**
 ***************************************************************************************************
 * Gets the conversion index of this signal.
 *
 * Gets the conversion index of the given signal and it's normalization standard.
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 * If the signal is in the structure Signals_Num_DNSC_tab then the new index is calculated by
 * calculating the difference in offsets of SIGNALS_MAXUSEDSIGNUM_DSC and the passed signal number.
 * As the Normalisation for the DSC structure is always 0, the Norm parameter is ignored when
 * checking the Signals_Num_DSC_tab structure.
 *
 * \param       SigNum      Number of signal
 * \param       Norm        Scale set factor: SIGNALS_NORM_CAN or SIGNALS_NORM_DIA
 * \return      Returns the index of the used conversion for this signal
 ***************************************************************************************************
 */
#if (SIGNALS_IS_DSC == 1)
    #define Signals_GetCnvIdx(SigNum, Norm)   (Signals_Num_DSC_tab[(SigNum)].CnvIdx[(0)])
#else
    #define Signals_GetCnvIdx(SigNum, Norm)   ( \
        ((SigNum) > SIGNALS_MAXUSEDSIGNUM_DSC) ? (Signals_Num_DNSC_tab[((SigNum) - SIGNALS_MAXUSEDSIGNUM_DSC - 1)].CnvIdx[(Norm)]) : \
                (Signals_Num_DSC_tab[(SigNum)].CnvIdx[(0)]) \
    )
#endif

/**
 ***************************************************************************************************
 * Gets the bit length of a signal.
 *
 * Gets the length of the external signal in bits by signal number and normalization standard
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 * If the signal is in the structure Signals_Num_DNSC_tab then the new index is calculated by
 * calculating the difference in offsets of SIGNALS_MAXUSEDSIGNUM_DSC and the passed signal number.
 * As the Normalisation for the DSC structure is always 0, the Norm parameter is ignored when
 * checking the Signals_Num_DSC_tab structure.
 *
 * \param       SigNum      Number of signal
 * \param       Norm        Scale set factor: SIGNALS_NORM_CAN or SIGNALS_NORM_DIA
 * \return      Returns the length in Bits of the signal
 ***************************************************************************************************
 */
#if (SIGNALS_IS_DSC == 1)
    #define Signals_GetSigLngth(SigNum, Norm)                                                            \
    (                                                                                                    \
        (((SigNum) <= (SIGNALS_MAXUSEDSIGNUM_DSC)) ?                                                         \
        (Signals_Num_DSC_tab[(SigNum)].LimVal[(0)] & SIGNALS_BITLNGTH_MASK) :                             \
        (((SigNum) <= SIGNALS_MAXUSEDSIGNUMBITCOMBINE) ?                                                 \
        (Signals_GetBCLength((SigNum))) :                                                                \
        (((SigNum) <= SIGNALS_MAXUSEDSIGNUMVIRT) ?                                                      \
        (Signals_VirtFct_CA[((SigNum) - (SIGNALS_OFSVIRTSIGNUM))].SigLngth_u8):                          \
        (((SigNum) <= SIGNALS_MAXUSEDSIGNUMADVVIRT) ?                                                   \
        (Signals_VirtFctAdv_CA[((SigNum) - (SIGNALS_OFSADVVIRTSIGNUM))].SigLngth_u16):                    \
        ((((SigNum) <= SIGNALS_MAXUSEDSIGNUMFID)&&((SigNum) > SIGNALS_MAXUSEDSIGNUMARRAY))?              \
        SIGNALS_FID_SIGNAL_MAX_LENGTH :0)))))                                                            \
    )
#else
    #define Signals_GetSigLngth(SigNum, Norm)                                                            \
    (                                                                                                    \
        (((SigNum) <= (SIGNALS_MAXUSEDSIGNUM_DNSC)) ?                                                         \
        (((SigNum) > SIGNALS_MAXUSEDSIGNUM_DSC) ? (Signals_Num_DNSC_tab[((SigNum) - SIGNALS_MAXUSEDSIGNUM_DSC - 1)].LimVal[(Norm)] & SIGNALS_BITLNGTH_MASK) : \
        (Signals_Num_DSC_tab[(SigNum)].LimVal[(0)] & SIGNALS_BITLNGTH_MASK)) : \
        (((SigNum) <= SIGNALS_MAXUSEDSIGNUMBITCOMBINE) ?                                                 \
        (Signals_GetBCLength((SigNum))) :                                                                \
        (((SigNum) <= SIGNALS_MAXUSEDSIGNUMVIRT) ?                                                      \
        (Signals_VirtFct_CA[((SigNum) - (SIGNALS_OFSVIRTSIGNUM))].SigLngth_u8):                          \
        (((SigNum) <= SIGNALS_MAXUSEDSIGNUMADVVIRT) ?                                                   \
        (Signals_VirtFctAdv_CA[((SigNum) - (SIGNALS_OFSADVVIRTSIGNUM))].SigLngth_u16):                    \
        ((((SigNum) <= SIGNALS_MAXUSEDSIGNUMFID)&&((SigNum) > SIGNALS_MAXUSEDSIGNUMARRAY))?              \
        SIGNALS_FID_SIGNAL_MAX_LENGTH :0)))))                                                            \
    )
#endif

/**
 ***************************************************************************************************
 * Gets the bit encoded information of a signal which include signal length, sign support , data type.
 *
 *
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 * If the signal is in the structure Signals_Num_DNSC_tab then the new index is calculated by
 * calculating the difference in offsets of SIGNALS_MAXUSEDSIGNUM_DSC and the passed signal number.
 * As the Normalisation for the DSC structure is always 0, the Norm parameter is ignored when
 * checking the Signals_Num_DSC_tab structure.
 *
 * \param       SigNum      Number of signal
 * \param       Norm        Scale set factor: SIGNALS_NORM_CAN or SIGNALS_NORM_DIA
 * \return      Returns the bit encoded data
 ***************************************************************************************************
 */
#if (SIGNALS_IS_DSC == 1)
    #define Signals_GetExtType(SigNum, Norm) Signals_Num_DSC_tab[(SigNum)].LimVal[(0)]
#else
    #define Signals_GetExtType(SigNum, Norm) ( \
            ((SigNum) > SIGNALS_MAXUSEDSIGNUM_DSC) ? (Signals_Num_DNSC_tab[((SigNum) - SIGNALS_MAXUSEDSIGNUM_DSC - 1)].LimVal[(Norm)]) : \
                (Signals_Num_DSC_tab[(SigNum)].LimVal[(0)]) \
    )
#endif


/**
 ***************************************************************************************************
 * Reads the conversion formula factor Val.
 *
 * Reads the conversion formula factor Val from the conversion Val and corrects the sign
 * information, if necessary
 * Watch out - this macro doesn't check for the validity of the conversion index!
 * Use it only in an environment, where a valid conversion index can be ensured!

 * \param       CnvIdx     Cnversion formula Val
 * \return      Returns the signed corrected Val for the conversion factor
 ***************************************************************************************************
 */
#define Signals_GetFac(CnvIdx) (Signals_CnvTabLin[CnvIdx].Fac)

/**
 ***************************************************************************************************
 * Reads the conversion formula real factor value.
 *
 * Reads the conversion formula factor Value from the float conversion structure.
 * .
 * Watch out - this macro doesn't check for the validity of the conversion index!
 * Use it only in an environment, where a valid conversion index can be ensured!
 * Here the conversion index taken from the structure Signals_Num_DSC_tab or Signals_Num_DNSC_tab
 * must be passed

 * \param       CnvIdx     Cnversion formula Val
 * \return      Returns the signed corrected Val for the conversion factor
 ***************************************************************************************************
 */

#define Signals_GetFac_F(CnvIdx) (Signals_CnvTabLin_F[((CnvIdx) - SIGNALS_MAXLINCNVIDX - 1)].Fac)

/**
 ***************************************************************************************************
 * Reads the conversion formula offset Val.
 *
 * Reads the conversion formula factor offset from the conversion Val and corrects the sign
 * information, if necessary
 * Watch out - this macro doesn't check for the validity of the conversion index!
 * Use it only in an environment, where a valid conversion index can be ensured!
 *
 * \param       CnvIdx     Cnversion formula index
 * \return      Returns the signed corrected Val for the conversion offset Val
 ***************************************************************************************************
 */
#define Signals_GetOfs(CnvIdx) (Signals_CnvTabLin[CnvIdx].Ofs)

/**
 ***************************************************************************************************
 * Reads the conversion formula real offset value.
 *
 * Reads the conversion formula offset Value from the float conversion structure.
 * .
 * Watch out - this macro doesn't check for the validity of the conversion index!
 * Use it only in an environment, where a valid conversion index can be ensured!
 * Here the conversion index taken from the structure Signals_Num_DSC_tab or Signals_Num_DNSC_tab
 * must be passed

 * \param       CnvIdx     Cnversion formula Val
 * \return      Returns the signed corrected Val for the conversion factor
 ***************************************************************************************************
 */

#define Signals_GetOfs_F(CnvIdx) (Signals_CnvTabLin_F[((CnvIdx) - SIGNALS_MAXLINCNVIDX - 1)].Ofs)

/**
 ***************************************************************************************************
 * Reads the conversion formula normalization Val.
 *
 * Reads the conversion formula normalization Val from the conversion Val.
 * Watch out - this macro doesn't check for the validity of the conversion index!
 * Use it only in an environment, where a valid conversion index can be ensured!
 *
 * \param       CnvIdx     Cnversion formula index
 * \return      Returns the signed corrected Val for the conversion normalization Val
 ***************************************************************************************************
 */
#define Signals_GetNorm(CnvIdx) (Signals_CnvTabLin[CnvIdx].Norm)

/**
 ***************************************************************************************************
 * Reads the start bit of a binary conversion formula.
 *
 * Reads the start bit of a binary conversion formula.
 * Watch out - this macro doesn't check for the validity of the conversion index!
 * Use it only in an environment, where a valid conversion index can be ensured!
 *
 * \param       CnvIdx      Conversion formula index
 * \return      returns the start bit
 ***************************************************************************************************
 */
#define Signals_GetStrtPos(CnvIdx)  ( \
                    (uint8)((Signals_CnvTabBin[((CnvIdx) - (SIGNALS_MAXLINCNVIDX_F) - 1)]) \
                    >> (SIGNALS_STRTPOS_OFFSET)))

/**
 ***************************************************************************************************
 * Reads the bit length of a binary conversion formula.
 *
 * Reads the bit length of a binary conversion formula.
 * Watch out - this macro doesn't check for the validity of the conversion index!
 * Use it only in an environment, where a valid conversion index can be ensured!
 *
 * \param       CnvIdx      Conversion formula index
 * \return      returns the bit length
 ***************************************************************************************************
 */
#define Signals_GetBitLngth(CnvIdx) ( \
                    (uint8)((Signals_CnvTabBin[((CnvIdx) - (SIGNALS_MAXLINCNVIDX_F) - 1)]) & \
                    (SIGNALS_BITLNGTH_MASK)))

/**
 ***************************************************************************************************
 * Checks wether a signal number is valid.
 *
 * Checks wether the given signal number is valid, i.e. greater than zero and less or equal
 * than the maximum number of signals.
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 *
 * \param       SigNum  Signal number
 * \return      Returns wether the signal number is valid
 * \retval      TRUE    If the signal number is valid
 * \retval      FALSE   If the signal number is not valid
 ***************************************************************************************************
 */
#define Signals_SigNumValid(SigNum) (                                                               \
                                      (((SigNum) > 0) && ((SigNum) <= SIGNALS_MAXUSEDSIGNUMFID)) ?\
                                      (TRUE) : (FALSE)                                              \
                                    )

/**
 ***************************************************************************************************
 * Checks wether a signal number is a number of a standard signal.
 *
 * Checks wether the given signal number is valid, i.e. greater than zero and less or equal
 * than the maximum number of std. signals.
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 *
 * \param       SigNum  Signal number
 * \return      Returns wether the signal number is valid
 * \retval      TRUE    If the signal number is valid
 * \retval      FALSE   If the signal number is not valid
 ***************************************************************************************************
 */
#define Signals_SigNumStd(SigNum)   ((((SigNum) > 0) && ((SigNum) <= SIGNALS_MAXUSEDSIGNUM_DNSC)) ? \
                                    (TRUE) : (FALSE))

/**
 ***************************************************************************************************
 * Checks wether a signal number is a number of a virtual signal.
 *
 * Checks wether the given signal number is valid, i.e. greater than the mxaimum std. number
 * and less or equal than the maximum number of virtual signals.
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 *
 * \param       SigNum  Signal number
 * \return      Returns wether the signal number is valid
 * \retval      TRUE    If the signal number is valid
 * \retval      FALSE   If the signal number is not valid
 ***************************************************************************************************
 */
#define Signals_SigNumVirt(SigNum)  ((((SigNum) > SIGNALS_MAXUSEDSIGNUMBITCOMBINE) &&  \
                                    ((SigNum) <= SIGNALS_MAXUSEDSIGNUMVIRT)) ? (TRUE) : (FALSE))

/**
 ***************************************************************************************************
 * Checks wether a signal number is a number of a array signal.
 *
 * Checks wether the given signal number is valid, i.e. greater than the maximum vitual number
 * and less or equal than the maximum number of array signals.
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 *
 * \param       SigNum  Signal number
 * \return      Returns wether the signal number is valid array signal or not
 * \retval      TRUE    If the signal number is valid
 * \retval      FALSE   If the signal number is not valid
 ***************************************************************************************************
 */
#define Signals_SigNumArray(SigNum)  ((((SigNum) > SIGNALS_MAXUSEDSIGNUMADVVIRT) && ((SigNum) <= SIGNALS_MAXUSEDSIGNUMARRAY)) ? (TRUE) : (FALSE))

/**
 ***************************************************************************************************
 * Checks whether a signal number belongs to a Fid signal class.
 *
 * Checks whether the given signal number is valid, i.e. greater than the maximum Array number
 * and less or equal than the maximum number of Fid signals.
 * Watch out - this macro doesn't check for the validity of the Signal number!
 * Use it only in an environment, where a valid Signal number can be ensured!
 *
 * \param       SigNum  Signal number
 * \return      Returns whether the signal number is a valid FId Signal
 * \retval      TRUE    If the signal number is valid
 * \retval      FALSE   If the signal number is not valid
 ***************************************************************************************************
 */
#define Signals_SigNumFId(SigNum)  ((((SigNum) > SIGNALS_MAXUSEDSIGNUMARRAY) &&  \
                                    ((SigNum) <= SIGNALS_MAXUSEDSIGNUMFID)) ? (TRUE) : (FALSE))


/**
 ***************************************************************************************************
 * Checks wether the normalization value is valid.
 *
 * Check wether the given normalization value is valid.
 *
 * \param       Norm    Scale set factor: SIGNALS_NORM_CAN or SIGNALS_NORM_DIA
 * \return      returns wether the normalization valu is valid
 * \retval      TRUE    If the value is valid
 * \retval      FALSE   If the value is not valid
 ***************************************************************************************************
 */
#define Signals_NormValid(Norm)     (((Norm) < SIGNALS_NORMNUMBER) ? (TRUE) : (FALSE))

/**
 ***************************************************************************************************
 * Checks wether the  conversion index is valid.
 *
 * Checks wether the  conversion index is valid, i.e. within zero and the maximum of conversion
 * indices.
 *
 * \param       CnvIdx      Conversion formula index
 * \return      returns wether the conversion index is valid
 * \retval      TRUE    If the index is valid
 * \retval      FALSE   If the index is not valid
 ***************************************************************************************************
 */
#define Signals_CnvIdxValid(CnvIdx) (((CnvIdx) <= SIGNALS_MAXCNVIDX) ? (TRUE) : (FALSE))


/**
 ***************************************************************************************************
 * Checks wether the conversion index is a valid float conversion type.
 *
 * Checks whether the float conversion index is valid ie it checks if the conversion index is
 * greater than the linear integer conversion index and lesser than the linear float conversion
 * index.
 *
 * \param       CnvIdx      Conversion formula index
 * \return      returns wether the conversion index is valid
 * \retval      TRUE    If the index is valid
 * \retval      FALSE   If the index is not valid
 ***************************************************************************************************
 */
#define Signals_FloatNonApplCnvIdxValid(CnvIdx) ((((CnvIdx) <= SIGNALS_MAXLINCNVIDX_F) && ((CnvIdx) > SIGNALS_MAXLINCNVIDX))  ? (TRUE) : (FALSE))

/**
 ***************************************************************************************************
 * Check wether the conversion index is binary or linear.
 *
 * Checks wether the conversion index points to a linear or to a binary conversion formula.
 * Watch out - this macro doesn't check for the validity of the conversion index!
 * Use it only in an environment, where a valid conversion index can be ensured!
 *
 * \param       CnvIdx      Conversion formula index
 * \return      returns wether the conversion formula is binary
 * \retval      TRUE    If the conversion index points to a binary conversion formula
 * \retval      FALSE   If the conversion index points to a linear conversion formula
 ***************************************************************************************************
 */
#define Signals_IsBinaryCnv(CnvIdx)\
(\
    ((((CnvIdx) > SIGNALS_MAXLINCNVIDX_F) && ((CnvIdx) <= SIGNALS_MAXCNVIDXNONAPPL)) ? TRUE : FALSE)\
)

/**
 ***************************************************************************************************
 * Signals_GetFloatExtLowLimit:
 * Returns the Low Limit of a signal with external representation as float.
 * Make sure that the index passed is valid as no checks are done here.
 *
 * \param       ExtLimId Index of the values in the structure
 * \param       Norm     Scale set factor: SIGNALS_NORM_CAN or SIGNALS_NORM_DIA
 * \retval      index    index of the Lowerlimit in the structure array
 ***************************************************************************************************
 */

#define Signals_GetFloatExtLowLimit(ExtLimId,Norm) (Signals_ExtLim_tab[ExtLimId].Limits_t[Norm].low_limit_r32)

/**
 ***************************************************************************************************
 * Signals_GetFloatExtHighLimit:
 * Returns the High Limit of a signal with external representation as float.
 * Make sure that the index passed is valid as no checks are done here.
 *
 * \param       ExtLimId Index of the values in the structure
 * \param       Norm     Scale set factor: SIGNALS_NORM_CAN or SIGNALS_NORM_DIA
 * \retval      index    index of the Lowerlimit in the structure array
 ***************************************************************************************************
 */

#define Signals_GetFloatExtHighLimit(ExtLimId,Norm) (Signals_ExtLim_tab[(ExtLimId)].Limits_t[(Norm)].high_limit_r32)

/**
 ***************************************************************************************************
 * Signals_GetFloatUnitConvFactor:
 * Returns the factor of a signal with external representation as float where unit
 * conversion is needed. Make sure that the index passed is valid as no checks are done here.
 *
 * \param       UnitConvId Index of the values in the structure
 * \param       Norm       Scale set factor: SIGNALS_NORM_CAN or SIGNALS_NORM_DIA
 * \retval      factor     value of the factor to be used in unit conversion
 ***************************************************************************************************
 */

#define Signals_GetFloatUnitConvFactor(UnitConvId,Norm) (Signals_UnitConvparam_tab[(UnitConvId)].UnitConvert_t[(Norm)].factor_r32)

/**
 ***************************************************************************************************
 * Signals_GetFloatUnitConvOffset:
 * Returns the offset of a signal with external representation as float where unit
 * conversion is needed
 * Make sure that the index passed is valid as no checks are done here.
 *
 * \param       UnitConvId Index of the values in the structure
 * \param       Norm       Scale set factor: SIGNALS_NORM_CAN or SIGNALS_NORM_DIA
 * \retval      factor     value of the offset to be used in unit conversion
 ***************************************************************************************************
 */

#define Signals_GetFloatUnitConvOffset(UnitConvId,Norm) (Signals_UnitConvparam_tab[(UnitConvId)].UnitConvert_t[(Norm)].offset_r32)

/**
 ***************************************************************************************************
 * Signals_FloatUnitConversionNeeded:
 * Checks if Unit conversion should be applied on the signal number given
 * Make sure that the Signal Number is valid as no checks are done here.
 *
 * \param       SigNum     Internal Signal Number
 * \retval      TRUE       Unit conversion needs to be applied
 * \retval      FALSE      Unit conversion does not need to be applied
 ***************************************************************************************************
 */
#define Signals_FloatUnitConversionNeeded(SigNum) ((((SigNum) > (SIGNALS_MAXUSEDSIGNUM_NOUNIT_DSC)) && ((SigNum) <= SIGNALS_MAXUSEDSIGNUM_DSC))? (TRUE): \
    ((((SigNum) > (SIGNALS_MAXUSEDSIGNUM_NOUNIT_DNSC)) && ((SigNum) <= SIGNALS_MAXUSEDSIGNUM_DNSC)) ? (TRUE) : (FALSE)))

/**
 ***************************************************************************************************
 * Signals_FloatLimitNeeded:
 * Checks if higher and lower limits are configured for the signal number given
 * Make sure that the Signal Number is valid as no checks are done here.
 *
 * \param       SigNum     Internal Signal Number
 * \retval      TRUE       Limits are present and signal value should be restricted
 * \retval      FALSE      No limits
 ***************************************************************************************************
 */

#define Signals_FloatLimitNeeded(SigNum) ((((SigNum) > (SIGNALS_MAXUSEDSIGNUM_NOLIM_NOUNITCNV_DSC)) && ((SigNum) <= (SIGNALS_MAXUSEDSIGNUMLIM_DSC)))? (TRUE) : \
        ((((SigNum) > (SIGNALS_MAXUSEDSIGNUM_NOLIM_NOUNITCNV_DNSC)) && ((SigNum) <= SIGNALS_MAXUSEDSIGNUMLIM_DNSC)) ? (TRUE) : (FALSE)))

/**
 ***************************************************************************************************
 * Signals_GetFloatUnitConversionId:
 * Returns the index of the unit converson factors in the structure
 * Make sure that the Signal Number is valid as no checks are done here.
 * Make sure the Signals_FloatUnivConversionNeeded returns true before call to this function.
 * If the Signal is in the DNSC structure then an offset from the DSC structure is added to
 * calculate the index.
 *
 * \param       SigNum     Internal Signal Number
 * \retval      TRUE       Unit conversion should be done
 * \retval      FALSE      Unit conversion not needed
 ***************************************************************************************************
 */
#if (SIGNALS_IS_DSC == 1)
    #define Signals_GetFloatUnitConversionId(SigNum) ((SigNum) - SIGNALS_MAXUSEDSIGNUM_NOUNIT_DSC - 1)
#else
    #define Signals_GetFloatUnitConversionId(SigNum) ( \
            ((SigNum) > SIGNALS_MAXUSEDSIGNUM_DSC) ? \
                    ((SIGNALS_MAXUSEDSIGNUM_DSC - SIGNALS_MAXUSEDSIGNUM_NOUNIT_DSC) + ((SigNum) - SIGNALS_MAXUSEDSIGNUM_NOUNIT_DNSC - 1)) : \
                    ((SigNum) - SIGNALS_MAXUSEDSIGNUM_NOUNIT_DSC - 1) \
)
#endif

/**
 ***************************************************************************************************
 * Signals_GetFloatUnitConversionId:
 * Returns the index of the limiting factors in the structure
 * Make sure that the Signal Number is valid as no checks are done here.
 * Make sure the Signals_FloatLimitNeeded returns true before call to this function.
 * If the Signal is in the DNSC structure then an offset from the DSC structure is added to
 * calculate the index.
 *
 * \param       SigNum     Internal Signal Number
 * \retval      TRUE       Limits are present and signal value should be restricted
 * \retval      FALSE      No limits
 ***************************************************************************************************
 */
#if (SIGNALS_IS_DSC == 1)
    #define Signals_GetFloatLimitId(SigNum) ((SigNum) - SIGNALS_MAXUSEDSIGNUM_NOLIM_NOUNITCNV_DSC - 1)
#else
    #define Signals_GetFloatLimitId(SigNum) ( \
        ((SigNum) > SIGNALS_MAXUSEDSIGNUM_DSC) ? \
                ((SIGNALS_MAXUSEDSIGNUMLIM_DSC - SIGNALS_MAXUSEDSIGNUM_NOLIM_NOUNITCNV_DSC) + ((SigNum) - SIGNALS_MAXUSEDSIGNUM_NOLIM_NOUNITCNV_DNSC - 1)) : \
                ((SigNum) - SIGNALS_MAXUSEDSIGNUM_NOLIM_NOUNITCNV_DSC - 1) \
)
#endif


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/** Type for the different normalization services                                                 */
typedef enum
{
    SIGNALS_NORM_DIA,
    SIGNALS_NORM_CAN,
    SIGNALS_NORMNUMBER
}Signals_NormType_t;

/** Type for the return values of the interface Signals_GetMapCurveArray */
enum
{
    SIGNALS_GET_I_SUCCEEDED_E,
    SIGNALS_GET_E_ERROR_E
};
/** Type for the datatype of a signal */
typedef enum
{
    SIGNALS_NOT_SUPPORTED,
    SIGNALS_DATATYPE_UINT8,
    SIGNALS_DATATYPE_UINT16,
    SIGNALS_DATATYPE_UINT32,
    SIGNALS_DATATYPE_SINT8,
    SIGNALS_DATATYPE_SINT16,
    SIGNALS_DATATYPE_SINT32,
    SIGNALS_DATATYPE_REAL32,
    SIGNALS_DATATYPE_BIT,
    SIGNALS_NO_DATATYPE
}Signals_Datatype_t;
/** Type for an internal signal number                                                            */
typedef uint16 Signals_Num_t;

/** Type for an external signal number                                                            */
typedef uint16 Signals_NumExt_t;

/** Type for the conversion formula index                                                         */
typedef uint16 Signals_CnvIdx_t;

/** Type for the signal datatype storage                                                          */
typedef uint8 Signals_SigType_t;

/** Type for the unit conversion and limiting of signals where external type is float*/
typedef Signals_Num_t FloatSpecialConversionIndex_t;

/* Type for storing a binary conversion formula                                                   */
typedef uint16 Signals_CnvFormBin_t;

/* Type for storing the limit value                                                               */
typedef uint8 Signals_Lim_t;

/** Structure for saving signal information when CAN and DIA are the same */
typedef struct
{
    void                *Msg_ad;                        /**< Pointer to ECU label                 */
    Signals_CnvIdx_t    CnvIdx[1];     /**< ParamaterVal for DIA and CAN       */
    Signals_Lim_t       LimVal[1];     /**< Number of Bits for linear conversion of
                                                             bit mask for binary conversion
                                                             This has a Bit encoding
                                                             bit 7   - Sign Support
                                                             bit 6   - Int / float type
                                                             bit 0-5 - Sig Length*/
    Signals_SigType_t   SigType;                        /**< Internal data type of this signal    */

}Signals_SigStructure_DSC_t;

/** Structure for saving signal information when CAN and DIA are not the same */
typedef struct
{
    void                *Msg_ad;                        /**< Pointer to ECU label                 */
    Signals_CnvIdx_t    CnvIdx[SIGNALS_NORMNUMBER];     /**< ParamaterVal for DSM, DIA, CAN       */
    Signals_Lim_t       LimVal[SIGNALS_NORMNUMBER];     /**< Number of Bits for linear conversion of
                                                             bit mask for binary conversion  .
															 This has a Bit encoding
															 bit 7   - Sign Support
															 bit 6   - Int / float type
															 bit 0-5 - Sig Length*/
    Signals_SigType_t   SigType;                        /**< Internal data type of this signal    */

}Signals_SigStructure_DNSC_t;

/** Structure for storing List of FIds  */
typedef struct
{
    const DSM_FIdType * FId_name;
}Signals_FIdType_t;

/** Structure for storing information for a free applicable signal                                */
typedef struct
{
    void                *Msg_ad;    /**< Pointer to ECU label                                     */
    Signals_SigType_t   SigTyp;     /**< Internal data type of this signal                        */
}Signals_FreeAppl_t;

/** Structure for storing a linear conversion formula                                             */
typedef struct
{
    sint32  Fac;                    /**< Factor value                                             */
    sint16  Ofs;                    /**< Offset value                                             */
    uint8   Norm;                   /**< Quantization value for factor                            */
}Signals_CnvFormLin_t;

/* Structure to store the factor and offset for a linear conversion using float arithmetic */
typedef struct
{
    real32  Fac;                    /**< Factor value                                             */
    real32  Ofs;                    /**< Offset value                                             */
}Signals_CnvFormLin_f_t;

/**
    Type for storage of a virtual signal function.
    This type is used to store the address of a function that is used for a virtual signal
*/
typedef struct
{
    uint32          (*Fct_p32)(sint32); /* Pointer to function                                    */
    sint32          Param_s32;          /* Additional parameter for passing with Signals_Get      */
    uint8           SigLngth_u8;        /* Length of Signal                                       */
}Signals_VirtFct_t;

/**
    Type for storage of a Advanced virtual signal function.
    This type is used to store the address of a function that is used for a advanced  virtual signal
*/

typedef struct
{
    uint8           (*Fct_p8)(uint8*, uint16*, uint16); /* Pointer to  advanced function          */
    uint16           SigLngth_u16;        /* Length of Signal                                       */
}Signals_VirtFctAdv_t;

/* Type for storage of the lower and upper limits of a signal with external representation in
 * real32 format. This structire is repeated in the structure Signals_ExtLim_t to provide support
 * for different signal Norms like CAN and DIA */

typedef struct
{
    real32 low_limit_r32;  /* Lower Limit of the external float Value */
    real32 high_limit_r32; /* Upper Limit of the external float Value */
}Signals_ExtLim_unit_t;

typedef struct
{
    Signals_ExtLim_unit_t Limits_t[SIGNALS_NORMNUMBER];
}Signals_ExtLim_t;

/* Type for storage of the factor and offset of a signal with external representation in
 * real32 format. This structire is repeated in the structure Signals_UnitConv_t to provide support
 * for different signal Norms like CAN and DIA */
typedef struct
{
    real32 factor_r32; /* Factor for Unit conversion */
    real32 offset_r32; /* Offset for Unit conversion */
}Signals_UnitConv_unit_t;

typedef struct
{
    Signals_UnitConv_unit_t UnitConvert_t[SIGNALS_NORMNUMBER];
}Signals_UnitConv_t;

/*
 ***************************************************************************************************
 * 16Bit pragmas
 ***************************************************************************************************
 */
__PRAGMA_USE__signals__50ms_1s__constant__x16__START
    extern const Signals_BitCombine_Struct_t Signals_BitCombine_tab[];
__PRAGMA_USE__signals__50ms_1s__constant__x16__END

/*
 ***************************************************************************************************
 * 32Bit pragmas
 ***************************************************************************************************
 */
__PRAGMA_USE__signals__50ms_1s__constant__x32__START
    extern const uint32 Signals_SigNotSupported;
	extern const real32 Signals_floatSigNotSupported;
__PRAGMA_USE__signals__50ms_1s__constant__x32__END

/*
 ***************************************************************************************************
 * Structure pragmas
 ***************************************************************************************************
 */
__PRAGMA_USE__signals__50ms_1s__constant__s32__START
    extern const Signals_SigStructure_DSC_t Signals_Num_DSC_tab[];
    extern const Signals_SigStructure_DNSC_t Signals_Num_DNSC_tab[];
    extern const Signals_CnvFormLin_t Signals_CnvTabLin [];
    extern const Signals_CnvFormLin_f_t Signals_CnvTabLin_F[];
    extern const Signals_CnvFormBin_t Signals_CnvTabBin[];
    extern const Signals_VirtFct_t Signals_VirtFct_CA[];
	extern const Signals_VirtFctAdv_t Signals_VirtFctAdv_CA[];
	extern const Signals_FIdType_t Signals_Fid_tab[];
    extern const Signals_ExtLim_t Signals_ExtLim_tab[];
    extern const Signals_UnitConv_t Signals_UnitConvparam_tab[];
__PRAGMA_USE__signals__50ms_1s__constant__s32__END

/*
 ***************************************************************************************************
 * Pragmas for functions in normal speed
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__signals__NormalSpeed__START
    uint32  Signals_CnvFromInt(sint32 Val, Signals_Num_t SigNum, Signals_NormType_t Norm,
                               uint8 Lim);
    sint32  Signals_CnvToInt(sint32 Val, Signals_Num_t SigNum, Signals_NormType_t Norm);

    uint32  Signals_Get(Signals_Num_t SigNum, Signals_NormType_t Norm);
    sint32  Signals_GetInt(Signals_Num_t SigNum);
    uint8   Signals_GetLngth(Signals_Num_t SigNum, Signals_NormType_t Norm);
    uint32 Signals_GetLngthExtnd(Signals_Num_t SigNum, Signals_NormType_t Norm);

    uint32  Signals_GetBitComb(Signals_Num_t SigNum_u16);
    uint8 Signals_GetArrayValue(Signals_Num_t SigNum, uint16 SizeBufferInBytes, uint8* ptBuffer);
    uint8 Signals_GetAdvanced(Signals_Num_t SigNum, Signals_NormType_t Norm, uint8* Buffer, uint16* Length, uint16 MaxLength);


	real32  Signals_Get_F(Signals_Num_t SigNum, Signals_NormType_t Norm);
	real32  Signals_GetInt_F(Signals_Num_t SigNum);

    #if (DIABAS_IFFLOATSIG_SC == 1)
	    uint8 Signals_CnvToIntAdvanced(Signals_Num_t SigNum_t, Signals_NormType_t Norm_t, const uint8* buffer_input_pu8, uint8* buffer_output_pu8, uint16* length_pu16, uint16 MaxLength_u16);
	    uint8 Signals_GetIntAdvanced(Signals_Num_t SigNum_t, uint8* buffer_pu8, uint16* length_pu16, uint16 MaxLength_u16);

	    Signals_Datatype_t Signals_GetIntDatTyp(Signals_Num_t SigNum_t);
	    Signals_Datatype_t Signals_GetExtDatTyp(Signals_Num_t SigNum_t, Signals_NormType_t Norm_t);
    #endif
__PRAGMA_USE__CODE__signals__NormalSpeed__END

#endif /* _SIGNALS_PUB_H */
