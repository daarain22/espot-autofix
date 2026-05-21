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
 * $Namespace_:\Comp\rba_ComScl$
 * $Class_____:C$
 * $Name______:rba_ComScl_Cubas_ComStackAdapter_Utils$
 * $Variant___:AR40.16.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/
#include "Std_Types.h"

/* ======================================================================== */
/* Type definition files (TDF)                                              */
/* ======================================================================== */
//#include CUBAS_COMSTACKADAPTER_UTILS_COMMON_H
#include <rba_ComScl_Cubas_ComStackAdapter_Utils.h>

/* ======================================================================== */
/* Parameter definition files (PCD)                                         */
/* ======================================================================== */

/* ======================================================================== */
/* Common header files (H) e.g. TMS470.h                                    */
/* ======================================================================== */

/* ======================================================================== */
/* Inline function files (INL)                                              */
/* ======================================================================== */

/* HEADER_FILES_END:                                                        */
/****************************************************************************/
/* Check here used switches.                                                */
/*                                                                          */
/* USED_SWITCHES:                                                           */

const uint32 rba_ComScl_BitMaskTable[33] =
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

#define FS_NETCANDEBUG_ON   TRUE
#define FS_NETGETSIGNAL_ON  TRUE
#define FS_NETSETSIGNAL_ON  TRUE
#define FS_NETPARITYCHECK_ON    TRUE
#define NTSIMULATION 123

#define FS_NETCANDEBUG FS_NETCANDEBUG_ON
#define FS_NETGETSIGNAL FS_NETGETSIGNAL_ON
#define FS_NETSETSIGNAL FS_NETSETSIGNAL_ON
#define FS_NETPARITYCHECK FS_NETPARITYCHECK_ON

#ifndef FS_NETGETSIGNAL
  #error (undefined function switch: FS_NETGETSIGNAL)
#endif
#ifndef FS_NETSETSIGNAL
  #error (undefined function switch: FS_NETSETSIGNAL)
#endif
#ifndef FS_NETPARITYCHECK
  #error (undefined function switch: FS_NETPARITYCHECK)
#endif

/* USED_SWITCHES_END:                                                       */
/****************************************************************************/
/* Write here supported switch settings.                                    */
/*                                                                          */
/* SUPPORTED_SWITCH_SETTINGS:                                               */
/*                                                                          */
/* FS_NETGETSIGNAL_ON, FS_NETGETSIGNAL_OFF                                  */
/* FS_NETSETSIGNAL_ON, FS_NETSETSIGNAL_OFF                                  */
/* FS_NETPARITYCHECK_ON, FS_NETPARITYCHECK_OFF                              */
/* FS_NETCANDEBUG_OFF, FS_NETCANDEBUG_ON                                    */
/*                                                                          */
/* SUPPORTED_SWITCH_SETTINGS_END:                                           */
/****************************************************************************/
/* Write here define expressions. Symbols cannot be used in headers!        */
/*                                                                          */
/* DEFINE_EXPRESSIONS:                                                      */
#if (!defined(NTSIMULATION))
#define rba_ComScl_ConvertBigEndianToHost_V(vektor_pub, length_ub)
#define rba_ComScl_ConvertHostToBigEndian_V(vektor_pub, length_ub)
#endif

/* DEFINE_EXPRESSIONS_END:                                                  */
/****************************************************************************/
/* Write here messages (incl. OIL statement), variables and constants.      */
/*                                                                          */
/* DATA_OBJECT_DEFINITIONS:                                                 */
#if (defined(NTSIMULATION))
void rba_ComScl_ConvertBigEndianToHost_V(uint8* vektor_pub, uint8 length_ub);
void rba_ComScl_ConvertHostToBigEndian_V(uint8* vektor_pub, uint8 length_ub);
void rba_ComScl_Invert_V(uint8* vektor_pub, uint8 length_ub);


void rba_ComScl_Invert_V(uint8* vektor_pub, uint8 length_ub)
{
  uint8 l_temp_UB, i;

  for(i=0;i<(length_ub/2);i++)
  {
    l_temp_UB                 = vektor_pub[i];
    vektor_pub[i]             = vektor_pub[length_ub-1-i];
    vektor_pub[length_ub-1-i] = l_temp_UB;
  }
}


void rba_ComScl_ConvertBigEndianToHost_V(uint8* vektor_pub, uint8 length_ub)
{
  rba_ComScl_Invert_V(vektor_pub, length_ub);
}

void rba_ComScl_ConvertHostToBigEndian_V(uint8* vektor_pub, uint8 length_ub)
{
  rba_ComScl_Invert_V(vektor_pub, length_ub);
}

#endif

/* DATA_OBJECT_DEFINITIONS_END:                                             */
/****************************************************************************/
/* Write here function definitions, incl. OIL statement.                    */
/*                                                                          */
/* FUNCTION_DEFINITIONS:                                                    */

#if (FS_NETCANDEBUG == FS_NETCANDEBUG_ON)
  #if(FS_NETGETSIGNAL == FS_NETGETSIGNAL_ON)


/*
 * Function : Convert_MotorolaFwLsb_To_MotorolaFwMsb  (fully support of Motorola format at CAN)
 *
 * Description
 * applicable only to motorola formats(motorola forward msb)
 * using the bit position(msb) and the bit size
 * calculates the lsb position which is used in the packsignal and unpacksignal functions
 *
 * Interface
 *   Input :   uint8 bitpos         //bit position of the msb bit of the signal in the pdu
 *             uint8 bitsize        //bit size of the signal
 *   Output :  uint8 bitpos         //lsb position of the signal
 *   Return : lsb position of the signal
 *
*/

uint8 Convert_MotorolaFwLsb_To_MotorolaFwMsb(uint8 bitpos, uint8 bitsize)
{
    uint8 length = 1;
    while(length < bitsize)
    {
        if(bitpos%8==0 && length<bitsize)
        {
            bitpos+=15;
            length++;

        }
        if(length<bitsize)
        {
            bitpos--;
            length++;
        }
    }
    return bitpos;
}

/*
 * Function : rba_ComScl_GetBytesUW_V  (fully support of Motorola format at CAN)
 *
 * Description
 * Copy a long value  into the CAN-Databuffer.
 * No range check, the caller has to take care about
 * correct range of all parameters.
 *
 * Interface
 *   Input :   (uint8*) DestData_pub,       // Pointer to the destination databuffer
 *             (uint8*) SourceData_pub,     // Pointer to the source databuffer (can)
 *             (uint8)  BitOffset_ub,       // Adress Offset inside the can databuffer
 *                                          // Range 0-63
 *             (uint8)  NoOfBytes           // Number of bytes to be copied
 *                                          // Range 1-8
 *             (boolean)   IntelFormat_b       // Format Selection (FALSE => Motorola, TRUE => Intel)
 *             (uint8)  MsgLength_ub        // Length of the complete CAN message [0...8 Byte]
 *             (uint8)  DestLength_ub       // Length destination data type (e.g. 4 for uint32)
 *
 *   Output :
 *   Return : value of the signal (data type depends on DestLength_ub)
 *   Extern : CAN-Buffers via data-pointer
 *
*/
/* Desc:  Set a number of Bytes in the data_pub, e.g. mailbox, with of Offset and a length */

void rba_ComScl_GetBytes_V(uint8* DestData_pub,
                    uint8* SourceData_pub,
                    uint8  BitOffset_ub,
                    uint8  NoOfBytes,
                    boolean   IntelFormat_b,
                    uint8  MsgLength_ub,
                    uint8  DestLength_ub)
{
  uint8 i;
  uint8 l_ByteOffset_UB;

  if((boolean)TRUE == IntelFormat_b)
  {
    /* calculate Byte-Offset */
    l_ByteOffset_UB = BitOffset_ub / 8;
    /* copy Data to mailbox Buffer */
    for(i=0; i<NoOfBytes; i++)
    {
      DestData_pub[(DestLength_ub-(uint8)1) - i] = SourceData_pub[l_ByteOffset_UB + i];
    }
    /* fill up all unused bytes with 0x00 */
    for(i=NoOfBytes; i<DestLength_ub; i++)
    {
      DestData_pub[(DestLength_ub-(uint8)1) - i] = 0x00;
    }
  }
  else
  {
    /* calculate Byte-Offset */
    l_ByteOffset_UB = (MsgLength_ub - BitOffset_ub/8 - (uint8)1);
    /* copy Data to mailbox Buffer */
    for(i=0; i<NoOfBytes; i++)
    {
      DestData_pub[(DestLength_ub-(uint8)1) - i] = SourceData_pub[l_ByteOffset_UB - i];
    }
    /* fill up all unused bytes with 0x00 */
    for(i=NoOfBytes; i<DestLength_ub; i++)
    {
      DestData_pub[(DestLength_ub-(uint8)1) - i] = 0x00;
    }
  }

  rba_ComScl_ConvertBigEndianToHost_V(DestData_pub, DestLength_ub);
}
/* end of function rba_ComScl_GetBytesUW_V */
  #endif

  #if(FS_NETSETSIGNAL == FS_NETSETSIGNAL_ON)

/*
 * Function : rba_ComScl_SetBytes_V  (fully support of Motorola format at CAN)
 *
 * Description
 * Copy a word value  into the CAN-Databuffer.
 * No range check, the caller has to take care about
 * correct range of all parameters.
 *
 * Interface
 *   Input :   (uint8*) DestData_pub,     // Pointer to the destination (can) databuffer
 *             (uint8*) SourceData_pub,   // Pointer to the source databuffer
 *             (uint8)  BitOffset_ub,     // Adress Offset inside the can databuffer
 *                                        // Range 0, 8, 16, 24, 32, 40, 48, 56.
 *             (uint8)  NoOfBytes         // Number of bytes to be copied
 *                                        // Range 1-8
 *             (boolean)   IntelFormat_b     // Format Selection (FALSE => Motorola, TRUE => Intel)
 *             (uint8)  MsgLength_ub      // Length of the complete CAN message [0...8 Byte]
 *             (uint8)  SourceLength_ub   // Length source data type (e.g. 4 for uint32)
 *
 *   Output :
 *   Return : value of the signal
 *   Extern : CAN-Buffers via data-pointer
 *
*/
/* Desc:  Set a number of Bytes in the data_pub, e.g. mailbox, with of Offset and a length */

void rba_ComScl_SetBytes_V(uint8* DestData_pub,
                    uint8* SourceData_pub,
                    uint8  BitOffset_ub,
                    uint8  NoOfBytes,
                    boolean   IntelFormat_b,
                    uint8  MsgLength_ub,
                    uint8  SourceLength_ub)
{
  uint8 i;
  uint8 l_ByteOffset_UB;

  rba_ComScl_ConvertHostToBigEndian_V(SourceData_pub, SourceLength_ub);

  if((boolean)TRUE == IntelFormat_b)
  {
    /* calculate Byte-Offset */
    l_ByteOffset_UB = BitOffset_ub / 8;
    /* copy Data to mailbox Buffer */
    for(i=0; i<NoOfBytes; i++)
    {
      DestData_pub[l_ByteOffset_UB + i] = SourceData_pub[(SourceLength_ub - (uint8)1) - i];
    }
  }
  else
  {
    /* calculate Byte-Offset */
    l_ByteOffset_UB = (MsgLength_ub - BitOffset_ub/8 - (uint8)1);
    /* copy Data to mailbox Buffer */
    for(i=0; i<NoOfBytes; i++)
    {
      DestData_pub[l_ByteOffset_UB - i] = SourceData_pub[(SourceLength_ub - (uint8)1) - i];
    }
  }

  rba_ComScl_ConvertBigEndianToHost_V(SourceData_pub, SourceLength_ub);
}
/* end of function rba_ComScl_SetBytes_V */
  #endif
#endif

#if(FS_NETPARITYCHECK == FS_NETPARITYCHECK_ON)
/*
 * Function : rba_ComScl_CalcParityUB_UB
 *
 * Description
 * Compute the parity of a byte.
 *
 * Interface
 *   Input :   (uint8)  ParityValueInput_ub // Value to compute Parity
 *
 *   Output :
 *   Return :  (uint8)  Parity_ub           // 01H if parity is odd
 *                                          // 00H if parity is even
 *
*/
/* Desc:  Compute the parity of a byte */

uint8 rba_ComScl_CalcParityUB_UB(uint8 ParityValueInput_ub)
{
  uint8 l_Parity_UB = 0;  /* Bitcounter  */
  uint8 l_ParityValue_UB; /* Bits to count */

  for (l_ParityValue_UB=ParityValueInput_ub; l_ParityValue_UB!=0; l_ParityValue_UB>>=1)
  {
    if((l_ParityValue_UB & (uint8)0x01) == (uint8)0x01)
    {
      l_Parity_UB++;
    }
  }
  return (l_Parity_UB&=(uint8)0x01);
}
/* end of function rba_ComScl_CalcParityUB_UB */
#endif


#if(FS_NETGETSIGNAL == FS_NETGETSIGNAL_ON)

uint32 rba_ComScl_UnPackSignal(const uint8* Src_Buf,
                             uint8 Bit_Pos,
                             uint8 Bitsize,
                             boolean  IntelFormat,
                             uint8 MsgLength)
{

    uint32 ByteNo;
    uint16 Bits_left;
    uint16 Total_BitsCopied;
    uint32 a_data;

    if(IntelFormat==FALSE)
    {
        Bit_Pos=Convert_MotorolaFwLsb_To_MotorolaFwMsb(Bit_Pos,Bitsize);
    }

    PARAM_UNUSED(MsgLength);
    /* Src_Buf = Src_Buf;  Introduced for MISRA sake. Will be removed by Optimiser anyway : MISRA 3673 warning :The object addressed by the pointer parameter  is not modified and so the pointer could be of type pointer to const.*/
    a_data = 0x00;

    /*Finding the 1st Byte No*/
    ByteNo = (uint32)(Bit_Pos >> 3);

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

        if(IntelFormat == TRUE)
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
/* end of function rba_ComScl_UnPackSignal */
#endif

#if(FS_NETSETSIGNAL == FS_NETSETSIGNAL_ON)

void rba_ComScl_PackSignal(uint8* Dest_Buf,
                            uint32 Src_Buf,
                            uint8 Bit_Pos,
                            uint8 Bitsize,
                            boolean IntelFormat,
                            uint8 MsgLength)
{

/* Bfx - AR specific service library is not used, for the signal packing operations for below reasons
 * 1. There is a function Bfx_GetBits which takes a variable of type (uint8/16/32), extracts bits from it,
 * returns the data in the same respective type(uint8/16/32).If this api is used in Com, there will still be many bit operations(Bitshift etc..)
 * which have to be performed in the Com code,hence there is no much help,as bit operations (significant in number) are done both in Com and SrvLib.
 */

    uint32 ByteNo;
    uint8 BitOffsetInByte;
    uint8 Mask;
    uint16 Bits_left;
    uint16 Total_BitsCopied;
    uint32 a_data;

    if(IntelFormat==FALSE)
    {
        Bit_Pos=Convert_MotorolaFwLsb_To_MotorolaFwMsb(Bit_Pos,Bitsize);
    }

    PARAM_UNUSED(MsgLength);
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
        Mask = (uint8) (~(rba_ComScl_BitMaskTable[Bitsize] << BitOffsetInByte));
        Total_BitsCopied = Bitsize;
    }

    *(Dest_Buf+ByteNo) = ((*(Dest_Buf+ByteNo)) & Mask)  | (uint8)a_data;

    while (Total_BitsCopied < Bitsize)
    {
        Bits_left = Bitsize - Total_BitsCopied;

        if(IntelFormat == TRUE)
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
/* end of function rba_ComScl_PackSignal */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.16.0.0; 0     13.01.2015 BSH4KOR
 *   CSCRM00755955	[ComStd][rba_Nds]AEEE-Pro 2014.2.0 tool compatibility changes
 *    required in ComStd modules
 *   CSCRM00766259	[ComStd]Integrate rba_Nds and rba_ComScl components into 
 *   PAC:ComStd AR40.16.0.0
 *   CSCRM00769996	[ComVeh] - Make BSW able to be processed with EcuWorX2014.2.1
 * 
 * AR40.2.0.1; 0     22.08.2014 BSH4KOR
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
