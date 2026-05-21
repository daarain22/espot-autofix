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

#ifndef _SRVB_BIT_H
#define _SRVB_BIT_H



/*** SRVB_PUTBITFIELDU32_LOCATION ***/
#if (SRVB_PUTBITFIELDU32_LOCATION == SRVB_LOCATION_CACHED)

    extern void SrvB_PutBitFieldU32(uint32* Base_pu32, uint32 Pos_u32, uint32 Len_u32, uint32 Val_u32);

#elif (SRVB_PUTBITFIELDU32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_PutBitFieldU32 SrvB_PutBitFieldU32_inline

#elif (SRVB_PUTBITFIELDU32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvB_PutBitFieldU32(uint32* Base_pu32, uint32 Pos_u32, uint32 Len_u32, uint32 Val_u32));

#else
    #error >>>> 'Configuration for SrvB_PutBitFieldU32 is not supported'

/* SRVB_PUTBITFIELDU32_LOCATION */
#endif


/*** SRVB_PUTBITFIELDU16_LOCATION ***/
#if (SRVB_PUTBITFIELDU16_LOCATION == SRVB_LOCATION_CACHED)

    extern void SrvB_PutBitFieldU16(uint16* Base_pu16, uint32 Pos_u32, uint32 Len_u32, uint16 Val_u16);

#elif (SRVB_PUTBITFIELDU16_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_PutBitFieldU16 SrvB_PutBitFieldU16_inline

#elif (SRVB_PUTBITFIELDU16_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvB_PutBitFieldU16(uint16* Base_pu16, uint32 Pos_u32, uint32 Len_u32, uint16 Val_u16));

#else
    #error >>>> 'Configuration for SrvB_PutBitFieldU16 is not supported'

/* SRVB_PUTBITFIELDU16_LOCATION */
#endif


/*** SRVB_PUTBITFIELDU8_LOCATION ***/
#if (SRVB_PUTBITFIELDU8_LOCATION == SRVB_LOCATION_CACHED)

    extern void SrvB_PutBitFieldU8(uint8 *Base_pu8, uint32 Pos_u32, uint32 Len_u32, uint8 Val_u8);

#elif (SRVB_PUTBITFIELDU8_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_PutBitFieldU8 SrvB_PutBitFieldU8_inline

#elif (SRVB_PUTBITFIELDU8_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvB_PutBitFieldU8(uint8 *Base_pu8, uint32 Pos_u32, uint32 Len_u32, uint8 Val_u8));

#else
    #error >>>> 'Configuration for SrvB_PutBitFieldU8 is not supported'

/* SRVB_PUTBITFIELDU8_LOCATION */
#endif


/*** SRVB_LEADINGONES_U32_S32_LOCATION ***/
#if (SRVB_LEADINGONES_U32_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_LeadingOnes_U32_S32(uint32 Base_u32);

#elif (SRVB_LEADINGONES_U32_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_LeadingOnes_U32_S32 SrvB_LeadingOnes_U32_S32_inline

#elif (SRVB_LEADINGONES_U32_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_LeadingOnes_U32_S32(uint32 Base_u32));

#else
    #error >>>> 'Configuration for SrvB_LeadingOnes_U32_S32 is not supported'

/* SRVB_LEADINGONES_U32_S32_LOCATION */
#endif


/*** SRVB_LEADINGZEROS_U32_S32_LOCATION ***/
#if (SRVB_LEADINGZEROS_U32_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_LeadingZeros_U32_S32(uint32 Base_u32);

#elif (SRVB_LEADINGZEROS_U32_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_LeadingZeros_U32_S32 SrvB_LeadingZeros_U32_S32_inline

#elif (SRVB_LEADINGZEROS_U32_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_LeadingZeros_U32_S32(uint32 Base_u32));

#else
    #error >>>> 'Configuration for SrvB_LeadingZeros_U32_S32 is not supported'

/* SRVB_LEADINGZEROS_U32_S32_LOCATION */
#endif


/*** SRVB_LEADINGSIGNS_S32_S32_LOCATION ***/
#if (SRVB_LEADINGSIGNS_S32_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_LeadingSigns_S32_S32(sint32 Base_s32);

#elif (SRVB_LEADINGSIGNS_S32_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_LeadingSigns_S32_S32 SrvB_LeadingSigns_S32_S32_inline

#elif (SRVB_LEADINGSIGNS_S32_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_LeadingSigns_S32_S32(sint32 Base_s32));

#else
    #error >>>> 'Configuration for SrvB_LeadingSigns_S32_S32 is not supported'

/* SRVB_LEADINGSIGNS_S32_S32_LOCATION */
#endif


/*** SRVB_BITPOSLSBU32_LOCATION ***/
#if (SRVB_BITPOSLSBU32_LOCATION == SRVB_LOCATION_CACHED)

    extern uint8 SrvB_BitPosLSBU32(uint32 Base_u32, bool HiLo_b);

#elif (SRVB_BITPOSLSBU32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_BitPosLSBU32 SrvB_BitPosLSBU32_inline

#elif (SRVB_BITPOSLSBU32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint8 SrvB_BitPosLSBU32(uint32 Base_u32, bool HiLo_b));

#else
    #error >>>> 'Configuration for SrvB_BitPosLSBU32 is not supported'

/* SRVB_BITPOSLSBU32_LOCATION */
#endif


/*** SRVB_BITPOSMSBU32_LOCATION ***/
#if (SRVB_BITPOSMSBU32_LOCATION == SRVB_LOCATION_CACHED)

    extern uint8 SrvB_BitPosMSBU32(uint32 Base_u32, bool HiLo_b);

#elif (SRVB_BITPOSMSBU32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_BitPosMSBU32 SrvB_BitPosMSBU32_inline

#elif (SRVB_BITPOSMSBU32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint8 SrvB_BitPosMSBU32(uint32 Base_u32, bool HiLo_b));

#else
    #error >>>> 'Configuration for SrvB_BitPosMSBU32 is not supported'

/* SRVB_BITPOSMSBU32_LOCATION */
#endif


/* SRVB_PARITYODD_S32_B_LOCATION ***************************************************************************************/
#if   (SRVB_PARITYODD_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_ParityOdd_S32_B (sint32 X_s32);

#elif (SRVB_PARITYODD_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_ParityOdd_S32_B      SrvB_ParityOdd_S32_B_inline

#elif (SRVB_PARITYODD_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_ParityOdd_S32_B (sint32 X_s32));

#else

    #error >>>> 'Configuration for SrvB_ParityOdd_S32_B not supported'

/* SRVB_PARITYODD_S32_B_LOCATION */
#endif


/* SRVB_PARITYODD_U32_B_LOCATION ******************************************************************************************/
#if   (SRVB_PARITYODD_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_ParityOdd_U32_B (uint32 X_u32);

#elif (SRVB_PARITYODD_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_ParityOdd_U32_B      SrvB_ParityOdd_U32_B_inline

#elif (SRVB_PARITYODD_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_ParityOdd_U32_B (uint32 X_u32));

#else

    #error >>>> 'Configuration for SrvB_ParityOdd_U32_B not supported'

/* SRVB_PARITYODD_B_LOCATION */
#endif


/* SRVB_PARITYEVEN_S32_B_LOCATION ******************************************************************************************/
#if   (SRVB_PARITYEVEN_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_ParityEven_S32_B(sint32 X_s32);

#elif (SRVB_PARITYEVEN_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_ParityEven_S32_B     SrvB_ParityEven_S32_B_inline

#elif (SRVB_PARITYEVEN_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_ParityEven_S32_B(sint32 X_s32));

#else

    #error >>>> 'Configuration for SrvB_ParityEven_S32_B not supported'

/* SRVB_PARITYEVEN_S32_B_LOCATION */
#endif


/* SRVB_PARITYEVEN_U32_B_LOCATION ******************************************************************************************/
#if   (SRVB_PARITYEVEN_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_ParityEven_U32_B(uint32 X_u32);

#elif (SRVB_PARITYEVEN_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_ParityEven_U32_B     SrvB_ParityEven_U32_B_inline

#elif (SRVB_PARITYEVEN_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_ParityEven_U32_B(uint32 X_u32));

#else

    #error >>>> 'Configuration for SrvB_ParityEven_U32_B not supported'

/* SRVB_PARITYEVEN_S32_B_LOCATION */
#endif


/* _SRVB_BIT_H */
#endif
