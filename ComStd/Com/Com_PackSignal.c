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
* $Name______:Com_PackSignal$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"
#define COM_START_SEC_CONST_32
#include "Com_MemMap.h"
/* FC_VariationPoint_START */
/* Bitmask table used for accessing signals within IPdu buffer */
CONST(uint32 ,COM_CONST) Com_BitMaskTable[33] =
{
    0x00000000u,
    0x00000001u,
    0x00000003u,
    0x00000007u,
    0x0000000Fu,
    0x0000001Fu,
    0x0000003Fu,
    0x0000007Fu,
    0x000000FFu,
    0x000001FFu,
    0x000003FFu,
    0x000007FFu,
    0x00000FFFu,
    0x00001FFFu,
    0x00003FFFu,
    0x00007FFFu,
    0x0000FFFFu,
    0x0001FFFFu,
    0x0003FFFFu,
    0x0007FFFFu,
    0x000FFFFFu,
    0x001FFFFFu,
    0x003FFFFFu,
    0x007FFFFFu,
    0x00FFFFFFu,
    0x01FFFFFFu,
    0x03FFFFFFu,
    0x07FFFFFFu,
    0x0FFFFFFFu,
    0x1FFFFFFFu,
    0x3FFFFFFFu,
    0x7FFFFFFFu,
    0xFFFFFFFFu,
};
/* FC_VariationPoint_END */
#define COM_STOP_SEC_CONST_32
#include "Com_MemMap.h"
/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_PackSignal
 Syntax           : void Com_PackSignal(uint8 Endianess,Com_BitpositionType Bit_Pos,
                    Com_BitsizeType Bitsize,uint32 Src_Buf,P2VAR(uint8, AUTOMATIC, COM_CODE) Dest_Buf)
 Description      : Internal function used for packing the signal into Ipdubuffer
 Parameter        : Endianess -> Little Endian/Big Endian
                  : Bit_Pos ->   Position of the signal in the ipdu
                  : Bitsize ->   Size of the signal
                  : Src_Buf ->   Buffer where signal data is available
                  : Dest_Buf ->  ponter to buffer where the signal data needs to be packed
 Return value     : None
***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_PackSignal(VAR(uint8, AUTOMATIC) Endianess,VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos,
                                    VAR(Com_BitsizeType, AUTOMATIC) Bitsize, VAR(uint32, AUTOMATIC) Src_Buf,
                                    P2VAR(uint8, AUTOMATIC, COM_APPL_DATA) Dest_Buf)
{

    /* Bfx - AR specific service library is not used, for the signal packing operations for below reasons
     * 1. There is a function Bfx_GetBits which takes a variable of type (uint8/16/32), extracts bits from it,
     * returns the data in the same respective type(uint8/16/32).If this api is used in Com, there will still be many bit operations(Bitshift etc..)
     * which have to be performed in the Com code,hence there is no much help,as bit operations (significant in number) are done both in Com and SrvLib.
     */

    VAR(PduLengthType, AUTOMATIC) ByteNo;
    VAR(uint8_least, AUTOMATIC) BitOffsetInByte;
    VAR(uint8, AUTOMATIC) Mask;
    VAR(uint16_least, AUTOMATIC) Bits_left;
    VAR(uint16_least, AUTOMATIC) Total_BitsCopied;
    VAR(uint32, AUTOMATIC) a_data;

    a_data = 0x00;

    if(Bitsize != 32u)
    {
        Src_Buf = Src_Buf & (~(0xFFFFFFFFu << Bitsize));
    }

    ByteNo = Bit_Pos >> 3;
    BitOffsetInByte = Bit_Pos - (ByteNo * 8);

    a_data = Src_Buf << BitOffsetInByte;

    /*If the value is within the same byte */
    if((((ByteNo*8)+8) - Bit_Pos) <= Bitsize)
    {
        Mask =(uint8)( ~(0xFFu << BitOffsetInByte));
        Total_BitsCopied = (((ByteNo*8)+8) - Bit_Pos);
    }
    /* If the value is spread across bytes */
    else
    {
        Mask = (uint8) (~(Com_BitMaskTable[Bitsize] << BitOffsetInByte));
        Total_BitsCopied = Bitsize;
    }

    *(Dest_Buf+ByteNo) = ((*(Dest_Buf+ByteNo)) & Mask)  | (uint8)a_data;

    while (Total_BitsCopied < Bitsize)
    {
        Bits_left = Bitsize - Total_BitsCopied;

        if(Endianess == COM_LITTLEENDIAN)
        {
            ByteNo++;
        }
        else
        {
            ByteNo--;
        }

        a_data = Src_Buf >> Total_BitsCopied;

        if(Bits_left >= 8)
        {
            *(Dest_Buf+ByteNo) = (uint8)a_data;
            Total_BitsCopied = Total_BitsCopied + 8;
        }
        else
        {
            Mask = (uint8)(0xFF << Bits_left);
            *(Dest_Buf+ByteNo) = *(Dest_Buf+ByteNo) & Mask;
            *(Dest_Buf+ByteNo) = *(Dest_Buf+ByteNo) | (uint8)a_data;

            Total_BitsCopied = Total_BitsCopied + Bits_left;
        }
    }

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/* FC_VariationPoint_START */
#if (defined(COM_TXSIG_FLOAT64SUPP) || defined (COM_TXGRPSIG_FLOAT64SUPP))
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_PackFloatSignal
 Syntax           : void Com_PackFloatSignal(uint8 Endianess,Com_BitpositionType Bit_Pos,
                    floa64 Src,P2VAR(uint8, AUTOMATIC, COM_CODE) Dest_Buf)
 Description      : Internal function used for packing the signal into Ipdubuffer
 Parameter        : Endianess -> Little Endian/Big Endian
                  : Bit_Pos ->   Position of the signal in the ipdu
                  : Src ->   Buffer where signal data is available
                  : Dest_Buf ->  ponter to buffer where the signal data needs to be packed
 Operation           : This function only packs Float64 signals into Tx Ipdu buffer.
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
FUNC(void, COM_CODE) Com_PackFloatSignal(VAR(uint8, AUTOMATIC) Endianess, VAR(Com_BitpositionType, AUTOMATIC) Bit_Pos,
                VAR(float64,AUTOMATIC) Src, P2VAR(uint8, AUTOMATIC, COM_APPL_DATA) Dest_Buf)
{

    VAR(PduLengthType, AUTOMATIC) ByteNo;
    VAR(PduLengthType, AUTOMATIC) NoofBytes;
    VAR(uint8_least, AUTOMATIC) BitOffsetInByte;

    /* Float64 data type has 8 bytes */
    NoofBytes = 8;
    ByteNo = Bit_Pos >> 3;
    BitOffsetInByte = (uint8)(Bit_Pos - (ByteNo * 8));

    if(BitOffsetInByte ==  0)
    {
        if(Endianess == COM_LITTLEENDIAN)
        {
            rba_BswSrv_MemCopy((Dest_Buf+ByteNo),&Src,NoofBytes);
        }
        else
        {
            uint8 index_u8;
            uint8 convdata_u8[8];

            /* This step is needed to perform bit operations on the Src data
             * bit operations cannot be performed on Float data type */
            rba_BswSrv_MemCopy(convdata_u8,&Src,NoofBytes);
            for(index_u8 = 0; index_u8 <NoofBytes; index_u8++,ByteNo--)
            {
                *(Dest_Buf+ByteNo) = convdata_u8[index_u8];
            }
        }
    }
    else
    {
        uint8 Mask;
        uint8 convdata_u8[8];

        /* This step is needed to perform bit operations on the Src data
         * bit operations cannot be performed on Float data type */
        rba_BswSrv_MemCopy(convdata_u8,&Src,NoofBytes);
        Mask = (uint8) (~(0xFF << BitOffsetInByte));
        /* Copy the first byte into the Ipdu buffer */
        *(Dest_Buf+ByteNo) = (uint8)((uint8)((uint8)(*(Dest_Buf+ByteNo)) & Mask)  | (uint8)(convdata_u8[0] << BitOffsetInByte));


        if(Endianess == COM_LITTLEENDIAN)
        {
            uint8 index_u8;
            /* Increment the byte number to point to the next byte */
            ByteNo++;
            /* LastByte_u8 =  (Bit_Pos + ((NoofBytes*8)-1)) >> 3;*/
            /* The last byte is copied outside the loop, hence run the loop for (NoofBytes-1) times */
            for(index_u8 = 0; index_u8 < (NoofBytes-1); ByteNo++,index_u8++)
            {
                /* Below Function is to be masked for protection ? */
                /* Copy the left over part of first byte and additional part of next byte into the Ipdu buffer */
                *(Dest_Buf+ByteNo) = (uint8)((uint8)(convdata_u8[index_u8] >> (8-BitOffsetInByte)) | (uint8)((convdata_u8[index_u8 + 1] << BitOffsetInByte)));
            }
            /* Copy the last byte into the Ipdu buffer */
            *(Dest_Buf+ByteNo) = (uint8)((*(Dest_Buf+ByteNo)) & (~Mask))  | (uint8)(convdata_u8[7] >> (8-BitOffsetInByte));
        }
        else
        {
            uint8 index_u8;
            /* LastByte_u8 =  (ByteNo - NoofBytes);*/
            /* Decrement the byte number to point to the next byte */
            ByteNo--;
            for(index_u8 = 0; index_u8 < (NoofBytes-1); ByteNo--,index_u8++)
            {
                /* Below Function is to be masked for protection */
                /* Copy the left over part of first byte and additional part of next byte into the Ipdu buffer */
                *(Dest_Buf+ByteNo) = (uint8)((uint8)(convdata_u8[index_u8] >> (8-BitOffsetInByte)) | (uint8)((convdata_u8[index_u8 + 1] << BitOffsetInByte)));
            }
            /* Copy the last byte into the Ipdu buffer */
            *(Dest_Buf+ByteNo) = (uint8)((*(Dest_Buf+ByteNo)) & (~Mask))  | (uint8)(convdata_u8[7] >> (8-BitOffsetInByte));
        }
    }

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
