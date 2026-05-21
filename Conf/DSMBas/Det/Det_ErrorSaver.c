/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
 #include "Det.h"

 /*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * functions
 ***************************************************************************************************
 */
FUNC(void, DET_CODE) Det_ErrorSaver(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
    static uint32  Det_Count_u32;

    // First occurrence of Det_ReportError
    static uint16  Det_FirstModuleId_u16=0;
    static uint8   Det_FirstInstanceId_u8=0;
    static uint8   Det_FirstApiId_u8=0;
    static uint8   Det_FirstErrorId_u8=0;

    // Last occurrence of Det_ReportError
    static uint16  Det_LastModuleId_u16=0;
    static uint8   Det_LastInstanceId_u8=0;
    static uint8   Det_LastApiId_u8=0;
    static uint8   Det_LastErrorId_u8=0;

    if ( Det_Count_u32 == 0 )
    {
        Det_FirstModuleId_u16 = ModuleId;
        Det_FirstInstanceId_u8 = InstanceId;
        Det_FirstApiId_u8 = ApiId;
        Det_FirstErrorId_u8 = ErrorId;
    }
    ++Det_Count_u32;

    Det_LastModuleId_u16 = ModuleId;
    Det_LastInstanceId_u8 = InstanceId;
    Det_LastApiId_u8 = ApiId;
    Det_LastErrorId_u8 = ErrorId;
    COMPILER_RB_PARAMUNUSED(Det_FirstModuleId_u16);
    COMPILER_RB_PARAMUNUSED(Det_FirstInstanceId_u8);
    COMPILER_RB_PARAMUNUSED(Det_FirstApiId_u8);
    COMPILER_RB_PARAMUNUSED(Det_FirstErrorId_u8);
    COMPILER_RB_PARAMUNUSED(Det_LastModuleId_u16);
    COMPILER_RB_PARAMUNUSED(Det_LastInstanceId_u8);
    COMPILER_RB_PARAMUNUSED(Det_LastApiId_u8);
    COMPILER_RB_PARAMUNUSED(Det_LastErrorId_u8);
}

