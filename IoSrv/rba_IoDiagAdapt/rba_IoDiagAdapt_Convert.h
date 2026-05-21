/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*
**********************************************************************************************************************
*! \rba_comp rba_IoDiagAdapt
*! @{
**********************************************************************************************************************
*/
#ifndef RBA_IODIAGADAPT_CONVERT_H
#define RBA_IODIAGADAPT_CONVERT_H


/*
**********************************************************************************************************************
* Function prototypes
**********************************************************************************************************************
*/
LOCAL_INLINE uint32 rba_IoDiagAdapt_ConvertNewDiagInfoMask2Legacy( uint32 stNewDiagBitMaskValue_u32 );
LOCAL_INLINE uint16 rba_IoDiagAdapt_ConvertNewDiagInfoMask2PmdMask( uint32 stNewDiagBitMaskValue_u32 );


/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
/*!
 * \brief Converts a Diag bitmask from the new format to the Mx17 format
 *
 * \param stNewDiagBitMaskValue_u32 Diagnostic information bitmask from the devices
 *
 * \return Diagnostic information bitmask in Mx17 format
 *
 * Mx17 legacy mask:
 *
 *                                                                SPI error
 *                                                                | COM error
 *                                                                | | open load
 *                                                                | | | overload
 *                updated since last call                         | | | | short circuit to battery
 *                | testimpulse since last call                   | | | | or overtemperature
 *                | | testimpulse running                         | | | | | overtemperature
 *                | | | testimpulse requested                     | | | | | | short circuit to ground
 *                | | | | central error flag                      | | | | | | | short circuit to battery
 *                | | | | | central overtemp. flag                | | | | | | | |
 *                | | | | | |                                     | | | | | | | |
 *                | | | | | | diag running(for tst verify)        | | | | | | | |
 *                | | | | | | | diag requested (for tst verify)   | | | | | | | |
 *                | | | | | | | |                                 | | | | | | | |
 *                | | | | | | | |                                 | | | | | | | |
 *                | | | | | | | |         TestedFlags             | | | | | | | |
 *                | | | | | | | |         OL                      | | | | | | | |
 *                | | | | | | | |         | OT                    | | | | | | | |
 *                | | | | | | | |         | | SCG                 | | | | | | | |
 *                | | | | | | | |         | | | SCB               | | | | | | | |
 *                | | | | | | | |         | | | |                 | | | | | | | |
 *                V V V V V V V V         V V V V                 V V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * staReturn_u32 |N| | | | | | | |0|0|0|0| | | | |0|0|0|0|0|0|0|0| | | | | | | | | valReturn
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               3130292827262524....            15            ...7 6 5 4 3 2 1 0
 *
 *
 *  new format of the mask:
 *
 *                updated since last call (new information)
 *                |
 *                | testimpulse since last call (testimpulse finished)
 *                | | testimpulse running
 *                | | | testimpulse requested
 *                | | | | diag running(for tst verify)
 *                | | | | | diag requested (for tst verify)
 *                | | | | | |
 *                | | | | | |         INFO central chip error flag
 *                | | | | | |         | INFO central chip overtemp. flag
 *                | | | | | |         | |
 *                | | | | | |         | |     SPI error
 *                | | | | | |         | |     | COM error
 *                | | | | | |         | |     | |
 *                | | | | | |         | |     | |         OL tested flag
 *                | | | | | |         | |     | |         | OT tested flag
 *                | | | | | |         | |     | |         | | SCG tested flag
 *                | | | | | |         | |     | |         | | | SCB tested flag
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |       OVL error (overload)
 *                | | | | | |         | |     | |         | | | |       | OL error (open load)
 *                | | | | | |         | |     | |         | | | |       | | OT error (overtemperature)
 *                | | | | | |         | |     | |         | | | |       | | | SCG error (short circuit to ground)
 *                | | | | | |         | |     | |         | | | |       | | | | SCB error (short circuit to battery)
 *                | | | | | |         | |     | |         | | | |       | | | | |
 *                V V V V V V         V V     V V         V V V V       V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * uint32        | | | | | | |0|0|0|0| | |0|0| | |0|0|0|0| | | | |0|0|0| | | | | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               31...           23              15          ...8 7 6 5 4 3 2 1 0
 *
 */
LOCAL_INLINE uint32 rba_IoDiagAdapt_ConvertNewDiagInfoMask2Legacy( uint32 stNewDiagBitMaskValue_u32 )
{
    uint32 stMx17DiagBitMaskValue_u32 = 0uL;

    /* SCB, SCG, OT, updated, testimpulse status flags */
    stMx17DiagBitMaskValue_u32 |=  ( stNewDiagBitMaskValue_u32 & 0xF0000007uL );

    /* SCB + OT */
    stMx17DiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00000001uL ) <<  3u );
    stMx17DiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00000004uL ) <<  1u );

    /* OVL */
    stMx17DiagBitMaskValue_u32 |=  ( stNewDiagBitMaskValue_u32 & 0x00000010uL );

    /* OL */
    stMx17DiagBitMaskValue_u32 |=  (( stNewDiagBitMaskValue_u32 & 0x00000008uL ) <<  2u );

    /* COM, SPI error */
    stMx17DiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00030000uL ) >>  10u );

    /* tested flags */
    stMx17DiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00000F00uL ) << 8u );

    /* diag reqested, diag running */
    stMx17DiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x0C000000uL ) >>  2u );

    /* central error flag, central overtemperature flag */
    stMx17DiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00300000uL ) <<  6u );

    return stMx17DiagBitMaskValue_u32;
}



/*!
 * \brief Converts a Diag bitmask from the new format to the Mx17 Pmd format
 *
 * \param stNewDiagBitMaskValue_u32 Diagnostic information bitmask from the devices
 *
 * \return Diagnostic information bitmask in Mx17 Pmd format
 *
 * Mx17 Pmd format:
 *
 *  +--------------------------------updated since last call (content of return value changed since last call)
 *  | +------------------------------testimpulse finished
 *  | | +----------------------------testimpulse running | diag running | diag requested
 *  | | | +--------------------------testimpulse requested
 *  | | | | +------------------------Testedflag OL
 *  | | | | | +----------------------Testedflag OT
 *  | | | | | | +--------------------Testedflag SCG
 *  | | | | | | | +------------------Testedflag SCB
 *  | | | | | | | | +----------------Error      SPI error
 *  | | | | | | | | | +--------------Error      COM error
 *  | | | | | | | | | | +------------Error      short circuit to ground
 *  | | | | | | | | | | | +----------Error      open load
 *  | | | | | | | | | | | | +--------Error      open load | overtemperature
 *  | | | | | | | | | | | | | +------Error      short circuit to bat | overtemperature
 *  | | | | | | | | | | | | | | +----Error      short circuit to bat | overtemperature | overload
 *  | | | | | | | | | | | | | | | +--Error      short circuit to bat
 *  V V V V V V V V V V V V V V V V
 * +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * | | | | | | | | | | | | | | | | | uint16 (typedef in Mx17 bit16)
 * +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *
 * new format of the mask:
 *
 *                updated since last call (new information)
 *                |
 *                | testimpulse since last call (testimpulse finished)
 *                | | testimpulse running
 *                | | | testimpulse requested
 *                | | | | diag running(for tst verify)
 *                | | | | | diag requested (for tst verify)
 *                | | | | | |
 *                | | | | | |         INFO central chip error flag
 *                | | | | | |         | INFO central chip overtemp. flag
 *                | | | | | |         | |
 *                | | | | | |         | |     SPI error
 *                | | | | | |         | |     | COM error
 *                | | | | | |         | |     | |
 *                | | | | | |         | |     | |         OL tested flag
 *                | | | | | |         | |     | |         | OT tested flag
 *                | | | | | |         | |     | |         | | SCG tested flag
 *                | | | | | |         | |     | |         | | | SCB tested flag
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |       OVL error (overload)
 *                | | | | | |         | |     | |         | | | |       | OL error (open load)
 *                | | | | | |         | |     | |         | | | |       | | OT error (overtemperature)
 *                | | | | | |         | |     | |         | | | |       | | | SCG error (short circuit to ground)
 *                | | | | | |         | |     | |         | | | |       | | | | SCB error (short circuit to battery)
 *                | | | | | |         | |     | |         | | | |       | | | | |
 *                V V V V V V         V V     V V         V V V V       V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * uint32        | | | | | | |0|0|0|0| | |0|0| | |0|0|0|0| | | | |0|0|0| | | | | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               31...           23              15          ...8 7 6 5 4 3 2 1 0
 *
 */
LOCAL_INLINE uint16 rba_IoDiagAdapt_ConvertNewDiagInfoMask2PmdMask( uint32 stNewDiagBitMaskValue_u32 )
{
    uint32 stMx17PmdDiagBitMaskValue_u32 = 0u;

    /* SCB, OT, OL, all Tested Flags */
    stMx17PmdDiagBitMaskValue_u32 |=  ( stNewDiagBitMaskValue_u32 & 0x00000F0DuL );
    stMx17PmdDiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x0000000DuL ) << 1u );
    stMx17PmdDiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00000001uL ) << 2u );
    stMx17PmdDiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00000004uL ) >> 1u );

    /* SCG */
    stMx17PmdDiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00000002uL ) << 4u );

    /* OVL */
    stMx17PmdDiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00000010uL ) >> 3u );

    /* SPI, COM error */
    stMx17PmdDiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x00030000uL ) >> 10u );

    /* new flag, test pulse status flags */
    stMx17PmdDiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0xF0000000uL ) >> 16u );

    /* diag requested flag is ored to test pulse running */
    stMx17PmdDiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x04000000uL ) >> 13u );

    /* diag running flag is ored to test pulse running */
    stMx17PmdDiagBitMaskValue_u32 |= (( stNewDiagBitMaskValue_u32 & 0x08000000uL ) >> 14u );

    return ( (uint16)stMx17PmdDiagBitMaskValue_u32 );
}


#endif /* RBA_IODIAGADAPT_CONVERT_H */

/*
*! @}
*/
