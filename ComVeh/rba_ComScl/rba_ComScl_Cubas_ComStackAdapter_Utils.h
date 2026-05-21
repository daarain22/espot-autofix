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
 * $Class_____:H$
 * $Name______:rba_ComScl_Cubas_ComStackAdapter_Utils$
 * $Variant___:AR40.16.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/
#ifndef __CUBAS_COMSTACKADAPTER_UTILS_COMMON_H_
#define __CUBAS_COMSTACKADAPTER_UTILS_COMMON_H_

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define C_Motorola_B  ((B)FALSE)
#define C_Intel_B     ((B)TRUE)

#define M_SetBitIntel(buf_pub,value_ub,AdrOfs_ub,length,format_ub,MsgLen_ub) \
 ((value_ub) ? ((buf_pub)[((AdrOfs_ub)/8)] |= (1<<((AdrOfs_ub)%8))) : (((buf_pub)[((AdrOfs_ub)/8)]) &= (~(1<<((AdrOfs_ub)%8)))))
#define M_SetBitMotorola(buf_pub,value_ub,AdrOfs_ub,length,format_ub,MsgLen_ub) \
 ((value_ub) ? ((buf_pub)[((MsgLen_ub)-1)-((AdrOfs_ub)/8)] |= (1<<((AdrOfs_ub)%8))) : (((buf_pub)[((MsgLen_ub)-1)-((AdrOfs_ub)/8)]) &= (~(1<<((AdrOfs_ub)%8)))))

#define M_GetBitIntel(buf_pub,AdrOfs_ub,len_ub,format_ub,MsgLen_ub) \
 (((buf_pub)[((AdrOfs_ub)/8)] & (1<<(((AdrOfs_ub)%8) ))) != 0)
#define M_GetBitMotorola(buf_pub,AdrOfs_ub,len_ub,format_ub,MsgLen_ub) \
 (((buf_pub)[((MsgLen_ub)-1)-((AdrOfs_ub)/8)] & (1<<((AdrOfs_ub) % 8))) != 0)


/* FUNCTION_PROTOTYPES:                                                     */
extern uint8 Convert_MotorolaFwLsb_To_MotorolaFwMsb(uint8 bitpos, uint8 bitsize);

extern void rba_ComScl_GetBytes_V(  uint8* DestData_pub,
                             uint8* SourceData_pub,
                             uint8  BitOffset_ub,
                             uint8  NoOfBytes,
                             boolean   IntelFormat_b,
                             uint8  MsgLength_ub,
                             uint8  DestLength_ub);

extern void rba_ComScl_SetBytes_V(  uint8* DestData_pub,
                             uint8* SourceData_pub,
                             uint8  BitOffset_ub,
                             uint8  NoOfBytes,
                             boolean   IntelFormat_b,
                             uint8  MsgLength_ub,
                             uint8  SourceLength_ub);

extern uint8 rba_ComScl_CalcParityUB_UB(uint8 ParityValueInput_ub);




extern uint32 rba_ComScl_UnPackSignal(const uint8* Src_Buf,
                                uint8 Bit_Pos,
                                uint8 Bitsize,
                                boolean  IntelFormat,
                                uint8 MsgLength);

extern void   rba_ComScl_PackSignal(uint8* Dest_Buf,
                                uint32 Src_Buf,
                                uint8 Bit_Pos,
                                uint8 Bitsize,
                                boolean IntelFormat,
                                uint8 MsgLength);


/****************************************************************************/
/* INLINE_FUNCTION_DEFINITIONS:                                             */

/*--------------------------------------------------------------------------*/
/* Desc:
   Reset Buffer
   PARMS : Buffer_PUB
 */
static inline void rba_ComScl_CUBAS_ComStackAdapter_ResetUnusedBytes_V(uint8* Buffer_PUB, uint8 Length_UB)
{
  uint8 i;
  for(i=0;i<Length_UB;i++)
  {
    *(Buffer_PUB+i) = 0;
  }
}
/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#endif /* __CUBAS_COMSTACKADAPTER_UTILS_COMMON_H_ */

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

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:rba_ComScl_Cubas_ComStackAdapter_Utils$
 **********************************************************************************************************************
</BASDKey>*/
