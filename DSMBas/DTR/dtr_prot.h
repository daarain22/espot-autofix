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
#ifndef _DTR_PROT_H
#define _DTR_PROT_H

/**
 ***************************************************************************************************
 * moduledescription
 *                      DTR = Diagnostic test result management private header file
 *
 * scope               int
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Special values to indicate a certain threshold(upper or lower) is not available */
#define DTR_NO_MIN                  0xFFFFu
#define DTR_NO_MAX                  0u
#define DTR_NO_MIN_SIGNED           0x7FFFu
#define DTR_NO_MAX_SIGNED           0x8000u

/* Masks for calculating the supported MID(for CAN) and TestID(for K Line) information as per the
   format specified by the ISO/SAE standard for tester communication */
#define DTR_SIZE_SECTION            32u
#define DTR_SUP_NEXT_SECT_MSK       0x1u
#define DTR_SUP_STRT_MSK            0x80000000uL

/* Mask to check if the limit is Max or Min for K-Line (based on MSB of component ID) */
#define DTR_CMP_TYP_MSK             0x80u

/* Due to the order of elements in the array DTR_ValType2CalcLim[] */
#define DTR_TST_VAL                 0x0u
#define DTR_UP_LIM                  0x2u
#define DTR_LO_LIM                  0x4u

/* Used for the return value of DTR_ConvKLineFrmt(), value due to order of elements in the array
   DTR_ValType2CalcLim[] */
#define DTR_CHCK_SHIFT_CONV         0x6u

/* Defines for the return value of DTR_ChckRawValLim() */
#define DTR_NO_LIM_EXCEED           0x0u
#define DTR_UP_LIM_EXCEED           0x1u
#define DTR_LO_LIM_EXCEED           0x2u

/* Mask to check if a UaSID refers to signed values (MSB is considered since the UaSIDs from 0x80
   indicate signed values as per the ISO/SAE standard) */
#define DTR_CHCK_SIGNED_VAL         0x80u


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

MEMLAY_USE_ENVRAM(extern uint16, DTR_valTst[]);
MEMLAY_USE_ENVRAM(extern uint16, DTR_valUpLim[]);
MEMLAY_USE_ENVRAM(extern uint16, DTR_valLoLim[]);

__PRAGMA_USE__dsm__1_5ms__constant__x16__START
extern const uint16 DTR_numElements;
extern const uint16 DTR_xFactRes;
extern const uint16 DTR_numSizeCAN;
extern const uint16 DTR_numSizeKLine;
__PRAGMA_USE__dsm__1_5ms__constant__x16__END

__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
extern const sint16 DTR_xOffset[];
extern const uint16 DTR_xFactor[];
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END

__PRAGMA_USE__dsm__1_5ms__constant__arr8__START
extern const uint8  DTR_numCompu[];
extern const uint8  DTR_numCANCompuId[];
__PRAGMA_USE__dsm__1_5ms__constant__arr8__END


__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
/* pointer to calibration parameters */
extern const uint8  * DTR_adNumCANTstId;     /* pointer to calibration parameters */
extern const uint8  * DTR_adNumCANOBDId;     /* pointer to calibration parameters */
extern const uint16 * DTR_adAsgnCANRslt;     /* pointer to calibration parameters */
extern const uint16 * DTR_adAsgnKLineRslt;   /* pointer to calibration parameters */
extern const uint8  * DTR_adKLineTstId;      /* pointer to calibration parameters */
extern const uint8  * DTR_adKLineCmpnId;     /* pointer to calibration parameters */
extern const sint16 * DTR_adKLineOffset;     /* pointer to calibration parameters */
extern const sint16 * DTR_adKLineFactor;     /* pointer to calibration parameters */
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END

/*
 ***************************************************************************************************
 * prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DTR_UpdCalPtr(void);

uint16 DTR_Conv(  sint32 valInp
                , sint32 valOffset
                , sint32 valFact
                , bool   valScalingId
                , uint8  valTarget);


void DTR_Clear(void);

bool DTR_SetLimits( uint16   valIdx
                  , uint16 * intDsblUpLim
                  , uint16 * intDsblLoLim);

uint8 DTR_ChckRawValLim( sint32 valResult
                       , sint32 valUpperLimReference
                       , sint32 valLowerLimReference
                       , uint8  stControl);


void DTR_CorrectTestVal(  uint8  stTstLimRawVal
                        , bool   valScalingId
                        , uint16 *valTst
                        , uint16 *valUpLim
                        , uint16 *valLoLim);

uint8 DTR_ConvKLineFrmt( uint8  * numCmpnId
                       , sint32 * valTst
                       , sint32 * valMinLimit
                       , sint32 * valMaxLimit);

bool DTR_IsCenSuppd(uint16 numDTR);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif /* _DTR_PROT_H */
