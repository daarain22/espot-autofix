/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C$
* $Name______:DcmCore_DslDsd_SignalLib$
* $Variant___:AR40.10.0.0$
* $Revision__:4$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**The below function is enabled when RDBI/WDBI with atleast one sender receiver signal is enabled or RC service with
 * atleast one fixed length signal is available or OBD Model wiht atleast one PID of sender receiver type is available*/
#if (((DCM_CFG_DSP_WRITEDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_WRITE_SR_ENABLED != DCM_CFG_OFF ))      ||            \
     ((DCM_CFG_DSPOBDSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_OBDMODE1_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_DSP_OBDMODE1_SR_ENABLED!=DCM_CFG_OFF))               ||            \
     ((DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_READ_SR_ENABLED != DCM_CFG_OFF))         ||            \
     ((DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_ROUTINEVARLENGTH==DCM_CFG_OFF)))
/**
 **************************************************************************************************
 * Dcm_IsEndiannessConversionNecessary : API to check if endianness conversion is required or not,
 *                                       if the function returns true endianness conversion is triggered
 *                                       otherwise no
 *
 * \param           dataEndianType_en       :  The endianness type of the signal.
 *
 * \retval          boolean                 :
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
static FUNC(boolean,DCM_CODE) Dcm_IsEndiannessConversionNecessary(VAR(DcmDspEndiannessType,AUTOMATIC) dataEndianType_en)
{
    VAR(boolean,AUTOMATIC) flagConvStatus_b;

    /*Initialization of local variables*/
    /*MR12 RULE VIOLATION: The is required for implementation*/
    flagConvStatus_b = FALSE;

    if((LOW_BYTE_FIRST==CPU_BYTE_ORDER) && (DCM_BIG_ENDIAN==dataEndianType_en))
    {
        /*Endianness Conversion necessary, since cpu is of little endian and signal is of big endian*/
        /*MR12 RULE VIOLATION: The is required for implementation*/
        flagConvStatus_b = TRUE;
    }
    else if((HIGH_BYTE_FIRST==CPU_BYTE_ORDER) && (DCM_LITTLE_ENDIAN==dataEndianType_en))
    {
        /*Endianness Conversion necessary, since cpu is of big endian and signal is of little endian*/
        /*MR12 RULE VIOLATION: The is required for implementation*/
        flagConvStatus_b = TRUE;
    }
    else
    {
        /*Endianness Conversion not necessary*/
        /*MR12 RULE VIOLATION: The is required for implementation*/
        flagConvStatus_b = FALSE;
    }

    return flagConvStatus_b;
}
#endif

/**The below function is enabled when WDBI with atleast one sender receiver signal is enabled or RC service with
 * atleast one fixed length signal is available*/
#if (((DCM_CFG_DSP_WRITEDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_WRITE_SR_ENABLED != DCM_CFG_OFF ))   ||     \
     (DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF) && (DCM_CFG_ROUTINEVARLENGTH==DCM_CFG_OFF))
/**
 **************************************************************************************************
 * Dcm_GetSignal_u32 : API to get the Signal value from the request buffer
 *
 * \param           xDataType_en:   xDataType_en of the signal BOOLEAN/UINT8/SINT8 etc
 *                  posnStart_u16:   Start bit position of the signal
 *                  adrReqBuffer_u8:  Pointer to the request buffer
 *                  dataEndianness_En
 *
 * \retval          dataSignal_u32: Value of the signal
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(uint32,DCM_CODE) Dcm_GetSignal_u32(VAR(DcmDspDataType,AUTOMATIC) xDataType_en,
                                    VAR(uint16,AUTOMATIC) posnStart_u16,
                                    P2CONST(uint8, AUTOMATIC, DCM_INTERN_DATA) adrReqBuffer_u8,
                                    VAR(DcmDspEndiannessType,AUTOMATIC) dataEndianness_En)
{
    /* Local variables */
    VAR(uint16,AUTOMATIC) dataByteNum_u16;
    VAR(uint16,AUTOMATIC) dataSignal_u16;
    VAR(uint32,AUTOMATIC) dataSignal_u32;
    VAR(boolean,AUTOMATIC) flagConvStatus_b;

    /* Calculate the Byte position in the request buffer for this signal */
    dataByteNum_u16 = (uint16)((uint32)posnStart_u16/8u);
    dataSignal_u32  = 0;
    dataSignal_u16 = 0;
    /*MR12 RULE VIOLATION: The is required for implementation*/
    flagConvStatus_b = FALSE;

    switch(xDataType_en)
    {
        case DCM_BOOLEAN:
        {   /* Set the signal if the request boolean signal is set in the request */
            /*MR12 RULE VIOLATION: Type to uint32 is necessary*/
            dataSignal_u32 = (uint32)(((uint32)adrReqBuffer_u8[dataByteNum_u16]) & ((uint32)(0x1u<<((uint32)posnStart_u16%8u))));
            break;
        }
        case DCM_UINT8:
        case DCM_SINT8:
        {
            dataSignal_u32 = adrReqBuffer_u8[dataByteNum_u16];
            break;
        }
        case DCM_UINT16:
        case DCM_SINT16:
        {
            /* Copy the data from buffer by pointer typecast into an uint16 variable*/
            if(LOW_BYTE_FIRST==CPU_BYTE_ORDER)
            {
                /*Endianness Conversion necessary, since cpu is of little endian and signal is of big endian*/
                /* MR12 RULE 10.7 VIOLATION: An expression which is the result of a ~ or << operation has not been cast to its essential type. MISRA C:2012 Rule-10.7 */
                dataSignal_u16 = (uint16)(((uint16)adrReqBuffer_u8[dataByteNum_u16]) | ((uint16)(adrReqBuffer_u8[dataByteNum_u16 + 1u]) << 8u));
            }
            else
            {
                /*Endianness Conversion necessary, since cpu is of big endian and signal is of little endian*/
                /*MR12 RULE 10.8,12.2 VIOLATION: Type to uint16 is necessary*/
                dataSignal_u16 = (uint16)((uint16)((adrReqBuffer_u8[dataByteNum_u16]) << (uint8)8u) | (adrReqBuffer_u8[dataByteNum_u16 + 1u]));
            }

            /*Check if endianness conversion is necessary or not*/
            flagConvStatus_b=Dcm_IsEndiannessConversionNecessary(dataEndianness_En);

            /*TRIGGER Endianness conversion*/
            /*MR12 RULE VIOLATION: The is required for implementation*/
            if(TRUE==flagConvStatus_b)
            {
                DCM_ENDIANNESSCONVERSION16(dataSignal_u16);
            }

            dataSignal_u32 = (uint32)dataSignal_u16;
            break;
        }
        case DCM_UINT32:
        case DCM_SINT32:
        {

            if(LOW_BYTE_FIRST==CPU_BYTE_ORDER)
            {
                /*Endianness Conversion necessary, since cpu is of little endian and signal is of big endian*/
                 /* MR12 RULE 12.2,10.7 VIOLATION:: Right operand of shift operator is greater than or equal to the width of the essential type of the left operand. MISRA C:2012 Rule-12.2 */
                dataSignal_u32 = (uint32)((adrReqBuffer_u8[dataByteNum_u16]) | ((adrReqBuffer_u8[dataByteNum_u16 + 1u]) << (uint8)8u) | ((adrReqBuffer_u8[dataByteNum_u16 + 2u]) <<(uint8) 16u) | ((adrReqBuffer_u8[dataByteNum_u16 + 3u]) <<(uint8)24u));
            }
            else
            {
                /*Endianness Conversion necessary, since cpu is of big endian and signal is of little endian*/
                /* MR12 RULE 12.2,10.7 VIOLATION:: Right operand of shift operator is greater than or equal to the width of the essential type of the left operand. MISRA C:2012 Rule-12.2 */
                dataSignal_u32 = (uint32)(((adrReqBuffer_u8[dataByteNum_u16]) << (uint8)24u) | ((adrReqBuffer_u8[dataByteNum_u16 + 1u]) << (uint8)16u) | ((adrReqBuffer_u8[dataByteNum_u16 + 2u]) << (uint8)8u) | (adrReqBuffer_u8[dataByteNum_u16 + 3u]));
            }

            /*Check if endianness conversion is necessary or not*/
            flagConvStatus_b=Dcm_IsEndiannessConversionNecessary(dataEndianness_En);

            /*TRIGGER Endianness conversion*/
            /*MR12 RULE VIOLATION: The is required for implementation*/
            if(TRUE==flagConvStatus_b)
            {
                DCM_ENDIANNESSCONVERSION32(dataSignal_u32);
            }
            break;
        }
        default:
        {
            break;
        }
    }

    /* Check if endianness conversion is enabled for the active protocol or the routine */

    return(dataSignal_u32);


}
#endif


/**The below function is enabled when RDBI with atleast one sender receiver signal is enabled or RC service with
 * atleast one fixed length signal is available or OBD Model wiht atleast one PID of sender receiver type is available*/
#if (((DCM_CFG_DSPOBDSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_OBDMODE1_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_DSP_OBDMODE1_SR_ENABLED!=DCM_CFG_OFF)) ||            \
     ((DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_READ_SR_ENABLED != DCM_CFG_OFF)) ||     \
     ((DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF)&& (DCM_CFG_ROUTINEVARLENGTH==DCM_CFG_OFF)))

/**
 **************************************************************************************************
 * Dcm_StoreSignal : API to get the Store the Signal value to the response buffer
 *
 * \param           SignalSize:  The size of the signal in bits.
 *                  posnStart_u16:    Start bit position of the signal
 *                  adrRespBuffer_u8:  Pointer to the request buffer
 *                  dataSignalValue_u32: Signal value
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
FUNC(void,DCM_CODE) Dcm_StoreSignal(VAR(DcmDspDataType,AUTOMATIC) xDataType_en,
                                    VAR(uint16,AUTOMATIC) posnStart_u16,
                                    P2VAR(uint8, AUTOMATIC, DCM_INTERN_DATA) adrRespBuffer_u8,
                                    VAR(uint32,AUTOMATIC) dataSignalValue_u32,
                                    VAR(DcmDspEndiannessType,AUTOMATIC) dataEndianness_En)
{
    VAR(uint16,AUTOMATIC) dataByteNum_u16;
    VAR(uint16,AUTOMATIC) dataSignalValue_u16;
    VAR(boolean,AUTOMATIC) flagConvStatus_b;

    /*Initialization of local variables*/
    dataByteNum_u16 = (uint16)((uint32)posnStart_u16/8u);
    /*MR12 RULE VIOLATION: The is required for implementation*/
    flagConvStatus_b = FALSE;

    /*Check if endianness conversion is necessary or not*/
    flagConvStatus_b=Dcm_IsEndiannessConversionNecessary(dataEndianness_En);

    /* Store the signal in the buffer based on endianness conversion */
    switch(xDataType_en)
    {
        case DCM_BOOLEAN:
        {
            /* Set the Bit in the buffer if the signal value is set */
            if(dataSignalValue_u32 != 0u)
            {
                adrRespBuffer_u8[dataByteNum_u16] |= (uint8)(0x1u<<(posnStart_u16%8u));
                break;
            }
           
        }
        case DCM_UINT8:
        case DCM_SINT8:
        {
            adrRespBuffer_u8[dataByteNum_u16] = (uint8)(dataSignalValue_u32);
            break;
        }
        case DCM_UINT16:
        case DCM_SINT16:
        {
            dataSignalValue_u16=(uint16)dataSignalValue_u32;
            /*MR12 RULE VIOLATION: The is required for implementation*/
            if(FALSE!=flagConvStatus_b)
            {
                DCM_ENDIANNESSCONVERSION16(dataSignalValue_u16);
            }

            if(LOW_BYTE_FIRST==CPU_BYTE_ORDER)
            {
                /*Endianness Conversion necessary, since cpu is of little endian and signal is of big endian*/
                adrRespBuffer_u8[dataByteNum_u16] =  (uint8)(dataSignalValue_u16);
                adrRespBuffer_u8[dataByteNum_u16 + 1u] =  (uint8)(dataSignalValue_u16 >> 8u);
            }
            else
            {
                /*Endianness Conversion necessary, since cpu is of big endian and signal is of little endian*/
                adrRespBuffer_u8[dataByteNum_u16] =  (uint8)(dataSignalValue_u16 >> 8u);
                adrRespBuffer_u8[dataByteNum_u16 + 1u] =  (uint8)(dataSignalValue_u16);
            }

            break;
        }
        case DCM_UINT32:
        case DCM_SINT32:
        {
            /*MR12 RULE VIOLATION: The is required for implementation*/
            if(FALSE!=flagConvStatus_b)
            {
                DCM_ENDIANNESSCONVERSION32(dataSignalValue_u32);
            }

            if(LOW_BYTE_FIRST==CPU_BYTE_ORDER)
            {
                /*Endianness Conversion necessary, since cpu is of little endian and signal is of big endian*/
                adrRespBuffer_u8[dataByteNum_u16] =  (uint8)(dataSignalValue_u32);
                adrRespBuffer_u8[dataByteNum_u16 + 1u] =  (uint8)(dataSignalValue_u32 >> 8u);
                adrRespBuffer_u8[dataByteNum_u16 + 2u] =  (uint8)(dataSignalValue_u32 >> 16u);
                adrRespBuffer_u8[dataByteNum_u16 + 3u] =  (uint8)(dataSignalValue_u32 >> 24u);
            }
            else
            {
                /*Endianness Conversion necessary, since cpu is of big endian and signal is of little endian*/
                adrRespBuffer_u8[dataByteNum_u16] =  (uint8)(dataSignalValue_u32 >> 24u);
                adrRespBuffer_u8[dataByteNum_u16 + 1u] =  (uint8)(dataSignalValue_u32 >> 16u);
                adrRespBuffer_u8[dataByteNum_u16 + 2u] =  (uint8)(dataSignalValue_u32 >> 8u);
                adrRespBuffer_u8[dataByteNum_u16 + 3u] =  (uint8)(dataSignalValue_u32);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

#endif
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 4     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 3     19.04.2015 GET1COB
*   CSCRM00778907
* 
* AR40.10.0.0; 2     17.03.2015 MER3KOR
*   CSCRM00783074
* 
* AR40.10.0.0; 1     16.03.2015 BSY5KOR
*   CSCRM00783534
* 
* AR40.10.0.0; 0     17.02.2015 PJR4KOR
*   CSCRM00649704
* 
* AR40.9.0.0; 1     30.12.2014 GET1COB
*   CSCRM00741196
* 
* AR40.9.0.0; 0     17.09.2014 MER3KOR
*   CSCRM00706630
* 
* AR40.8.0.0; 5     14.08.2014 GET1COB
*   CSCRM00707984
* 
* AR40.8.0.0; 4     17.07.2014 PJR4KOR
*   CSCRM00675277
* 
* AR40.8.0.0; 3     14.07.2014 CRA4KOR
*   CSCRM00669932
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
