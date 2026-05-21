/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Com$
* $Class_____:C$
* $Name______:Com_UnpackSignal$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"
/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_UnpackSignal
 Syntax           : void Com_UnpackSignal(uint8 Endianess,Com_BitpositionType Bit_Pos, Com_BitsizeType Bitsize,
                    uint8 *Src_Buf)
 Description      : Internal function used for unpacking the signal from Ipdu Buffer
 Parameter        : Endianess,Bit_Pos,Bitsize,*Src_Buf
 Return value     : uint32
 ***************************************************************************************************/
/* MISRA RULE 81 VIOLATION: changing to const not required */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint32, COM_CODE) Com_UnpackSignal(VAR(uint8, AUTOMATIC) Endianess,
        VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos, VAR(Com_BitsizeType, AUTOMATIC) Bitsize,
        P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) Src_Buf)
        {

    /* Bfx - AR specific service library is not used, for the signal unpacking operations for below reasons
     *     1. There is a function Bfx_PutBits takes a variable of type of data (uint8/16/32) as source variable and a Input data pointer of same respective type (uint8/16/32),
        2. It takes bit string from a source variable and puts them in destination data ptr.
        On the similar lines,If this api is used in Com, there will still be many bit type operations which have to be performed in the Com code,
        Hence there is no much help, as bit operations (significant in number) are done both in Com and SrvLib
     */


    VAR(PduLengthType, AUTOMATIC) ByteNo;
    VAR(uint16, AUTOMATIC) Bits_left;
    VAR(uint16, AUTOMATIC) Total_BitsCopied;
    VAR(uint32, AUTOMATIC) a_data;
    /* Src_Buf = Src_Buf;  Introduced for MISRA sake. Will be removed by Optimiser anyway : MISRA 3673 warning :The object addressed by the pointer parameter  is not modified and so the pointer could be of type pointer to const.*/
    a_data = 0x00;

    /*Finding the 1st Byte No*/
    ByteNo = (PduLengthType)(Bit_Pos >> 3);

    if((((ByteNo*8)+8) - Bit_Pos)<= Bitsize)
    {
        /*This Part will be executed if the Signal is placed in more than 1 byte */
        Total_BitsCopied = (((ByteNo*8)+8) - Bit_Pos);

        a_data = *(Src_Buf + ByteNo)>> (Bit_Pos - (ByteNo *8));
    }
    else
    {
        /*This Part will be executed if the Signal is placed within the same byte */
        a_data = *(Src_Buf + ByteNo)>> (Bit_Pos - (ByteNo *8));
        a_data = a_data & (uint32)(~(0xFFu << Bitsize));
        Total_BitsCopied = Bitsize;
    }


    while (Total_BitsCopied < Bitsize)
    {
        Bits_left = Bitsize - Total_BitsCopied;

        if(Endianess != COM_BIGENDIAN)
        {
            ByteNo++;
        }
        else
        {
            ByteNo--;
        }

        if(Bits_left >= 8)
        {
            a_data = (uint32)(*(Src_Buf + ByteNo) << Total_BitsCopied) | a_data;
            Total_BitsCopied = Total_BitsCopied + 8;
        }
        else
        {
            a_data = (uint32)((*(Src_Buf + ByteNo) & (0xFF >> (8 - Bits_left))) << Total_BitsCopied)|(uint32)a_data;
            Total_BitsCopied = Total_BitsCopied + Bits_left;
        }

    }

    /*Return the Unpacked data*/
    return(a_data);




}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"


/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_UnpackOpaqueSignal
 Syntax           : void Com_UnpackOpaqueSignal(Com_BitpositionType Bit_Pos, Com_BitsizeType SignalLength,
                    uint8 *Src_Buf)
 Description      : Internal function used for unpacking a UINT8_N opaque signal from Ipdu Buffer
 Parameter        : Bit_Pos,SignalLength,*Src_Buf
 Return value     : uint32
 ***************************************************************************************************/
/* MISRA RULE 81 VIOLATION: changing to const not required */
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(uint32, COM_CODE) Com_UnpackOpaqueSignal(VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos, VAR(Com_BitsizeType, AUTOMATIC) SignalLength,
        P2CONST(uint8, AUTOMATIC, COM_APPL_DATA) Src_Buf)
        {


    VAR(uint16_least, AUTOMATIC) ByteNo;
    VAR(uint32, AUTOMATIC) a_data;
    /* Src_Buf = Src_Buf;  Introduced for MISRA sake. Will be removed by Optimiser anyway : MISRA 3673 warning :The object addressed by the pointer parameter  is not modified and so the pointer could be of type pointer to const.*/
    a_data = 0x00;

    /*Find the First Byte of the signal: Bit_Pos >> 8  */
    ByteNo = (Bit_Pos >> 3);

    while (SignalLength > 0)
    {
        a_data = (uint32)( a_data << 8) | (uint32)(*(Src_Buf + ByteNo));
        ByteNo ++;
        SignalLength--;
    }


    /*Return the Unpacked data*/
    return(a_data);

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/* FC_VariationPoint_START */

#if defined (COM_RXSIG_FLOAT64SUPP ) || defined(COM_RXGRPSIG_FLOAT64SUPP)
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_UnPackFloatSignal
 Syntax           : void Com_UnPackFloatSignal(uint8 Endianess,Com_BitpositionType Bit_Pos,
                    floa64 Src_Buf)
 Description      : Internal function used for packing the signal into Ipdubuffer
 Parameter        : Endianess -> Little Endian/Big Endian
                  : Bit_Pos ->   Position of the signal in the ipdu
                  : Src_Buf ->   Buffer where signal data is available
 Return value       :    The function returns the unpacked Float64 value
 Operation           : This function only packs Float64 signals/ group signals into Tx Ipdu buffer.
 There can be two possibilities in packing a float signal
 1. Signal lies in the byte boundary:
  If signal lies in byte boundary, then all the 8 bytes of float data (64 bits) is copied into the uint8 destination buffer using memcpy function

 2. Signal does not lie in the byte boundary:
  If the signal bit position is not in the byte boundary, then the first and last bytes are displaced from the byte boundary
  and need a bit copy of corresponding displaced bits. Where as the other 7 bytes of data can be copied with memcpy function
  i.e : If the Bit position of the signal is 21,
        1. first three bits are packed in 3rd byte of IPdu buffer with LSB being bit number 21.
        2. Next 7 bytes of float data is copied into the next 7 bytes of IPdu buffer
        3. The 11th byte of Ipdu buffer is then packed with remaining 5 bits of data.
 Return value     : None
***************************************************************************************************/
FUNC(float64, COM_CODE) Com_UnPackFloatSignal(VAR(uint8, AUTOMATIC) Endianess, VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos,
                P2CONST(uint8,AUTOMATIC,COM_APPL_DATA) Src_Buf)
{

    VAR(PduLengthType, AUTOMATIC) ByteNo;
    VAR(PduLengthType, AUTOMATIC) NoofBytes;
    VAR(uint8_least, AUTOMATIC) BitOffsetInByte;
    VAR(float64, AUTOMATIC) Dest_Buf_f64;
    VAR(uint8, AUTOMATIC) destdata_u8[8] = {0,0,0,0,0,0,0,0};

    /* Float64 data type has 8 bytes */
    NoofBytes = 8;
    ByteNo = Bit_Pos >> 3;
    BitOffsetInByte = (uint8)(Bit_Pos - (ByteNo * 8));

    if(BitOffsetInByte ==  0)
    {
        if(Endianess == COM_LITTLEENDIAN)
        {
            rba_BswSrv_MemCopy(destdata_u8,Src_Buf,NoofBytes);
        }
        else
        {
            uint8 index_u8;
            for(index_u8 = 0 ; index_u8 < NoofBytes; index_u8++,ByteNo--)
            {
                destdata_u8[index_u8] = *(Src_Buf+ByteNo);
            }
        }
    }
    else
    {
        uint8 index_u8;
        if(Endianess == COM_LITTLEENDIAN)
        {
            /* Run the loop for NoofBytes times with an offset to Ipdu buffer */
            for(index_u8 = 0; index_u8 < NoofBytes; index_u8++,ByteNo++)
            {
                /* Below Function is to be masked for protection ? */
                /* Copy the left over part of first byte and additional part of next byte into the Ipdu buffer */
                destdata_u8[index_u8] = (uint8)((uint8)(*(Src_Buf+ByteNo)) >> BitOffsetInByte) | ((*(Src_Buf+(ByteNo + 1))) << (8-BitOffsetInByte));
            }
        }
        else
        {
            /* Decrement the byte number to point to the next byte */
            for(index_u8 = 0; index_u8 < NoofBytes; index_u8++,ByteNo--)
            {
                /* Below Function is to be masked for protection ? */
                /* Copy the left over part of first byte and additional part of next byte into the Ipdu buffer */
                destdata_u8[index_u8] = (uint8)((*(Src_Buf+ByteNo)) >> BitOffsetInByte) | ((*(Src_Buf+(ByteNo -1))) << (8-BitOffsetInByte));
            }
        }
    }
    /* Convert the data into float64 type */
    rba_BswSrv_MemCopy(&Dest_Buf_f64,destdata_u8,NoofBytes);
    return(Dest_Buf_f64);
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

#endif
/* FC_VariationPoint_END */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00848828;CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     03.04.2015 BSH4KOR
*   CSCRM00823946;CSCRM00827954;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM0
*   0835835
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00684117	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00621295	[Com Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
*   CSCRM00675923	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00672785	[Com-AR40] Com_Constraints.ext: ComSignals - Validation Error
*   CSCRM00683412	[Com40]BSWDM shall contain the configured value fo the main 
*   cycle.
*   CSCRM00678330	[COM Ar40]BSW03/14 ComStack BMW Anpassung fuer _PduControl  
*   _PduCtrl_C - Platform
*   CSCRM00683522	[ComStd]BSW03/14 ComStack BMW Anpassung fuer 
*   Com_TriggerTransmit - Platform
*   CSCRM00682381	[ComStd]BSW03/14 ComStack BMW Anpassung fuer kein Warning bei 
*   konfiguierter aber nicht vorhandener PDU Gruppe - Platform
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 2     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00594522	[ComStd]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest 
*   understanding
*   CSCRM00587994	[Com4.0] Multi-Core Support
*   CSCRM00612067	[Com 4.0] Fix Errata 3815
*   CSCRM00587988	[COM40]Optimize of Com_Cfg_SchM.h_tpl
* 
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00587991	[SOMEIP] BMW 35up Ethernet Com Float support (64 Bit)
*   CSCRM00591803	[Com]Update ParamDefs of Components to prevent BCT warnings 
*   due to unused AR mandatory parameters
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00585613	[COM40]Generate correct symbolic names for ComSignal, 
*   ComSignalGroup and ComGroupSignal
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582024	[Com] oAW TypeSystem BugFix
*   CSCRM00584437	BugFix: [Com4.0] Fix problem with timing of Rx Timeout 
*   notification call
*   CSCRM00582034 [Com AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.9.0.0; 0     27.09.2013 KHS4KOR
*   CSCRM00559905	BMW 35up Ethernet Com Float support
*   CSCRM00568069	[ComStd] Add missing input actions to ComStd BAMF file
*   CSCRM00575409	[COM AR40]Com_IsTxScheduled  shall work properly if caller 
*   works in a different task as com_mainfunctiontx
*   CSCRM00574762	[Com] BMW35up Ethernet Com validation errors
*   CSCRM00577381	Com 4.0: fix errata 3677
* 
* AR40.8.0.0; 0     28.05.2013 KHS4KOR
*   CSCRM00518887 [Com-AR40]Use of service lib functions instead of own 
*   implementations
*   CSCRM00523877 [ComStd_AR40]Update OAW scripts for BswMd generation to use 
*   rba_ArxmlGen
*   CSCRM00514166 [Com40] Optimize critical sections - refactor Tx part handling
* 
* AR40.5.0.0; 1     28.12.2012 BIJ4KOR
*   CSCRM00412503 [ComStd]  ComIpduSize shall be moved to PduCollection as 
*   specified in AR4.0
* 
* $
*********************************************************************************************************
</BASDKey>*/
