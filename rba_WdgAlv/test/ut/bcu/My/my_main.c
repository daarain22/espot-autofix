//
// my_main.c
// Copyright (C) 2025 Robert Bosch GmbH. All rights reserved.
//
// This file is part of the Bosch BCU Framework
//

#include <bcu.h>
#include <bcu_scheduler.h>
// [BCU-GeneratedIncludes-Start]
#include "my_stubs.h"
// [BCU-GeneratedIncludes-End]

///////////////////////////////////////////////////////////////////////////////

// [BCU-Example-Start]
// Code inside this section will be deleted automatically. Do not edit.

///////////////////////////////////////////////////////////////////////////////
// Example: A simple Add() function to be tested

static sint16 My_Add(sint16 x, sint16 y)
{
    return x + y;
}

///////////////////////////////////////////////////////////////////////////////
// Example: C-Unit test of My_Add()

BCU_AUTO_TESTCASE(Test_rba_WdgAlv)
{
    BCU_TEST_ADD_TESTSPEC("TC_84d330393f8e");
    BCU_ASSERT_ARE_EQUAL(My_Add(10, 20), 30);
}

BCU_AUTO_TESTCASE(Test_rba_WdgAlv_alv_1ms)
{
    BCU_TEST_ADD_TESTSPEC("TC_913ecdabf100");
    BCU_ASSERT_ARE_EQUAL(My_Add(10, 20), 30);
}

BCU_AUTO_TESTCASE(Test_rba_WdgAlv_alv_10ms)
{
    BCU_TEST_ADD_TESTSPEC("TC_41372ce563ae");
    BCU_ASSERT_ARE_EQUAL(My_Add(10, 20), 30);
}

BCU_AUTO_TESTCASE(Test_rba_WdgAlv_mode_switch)
{
    BCU_TEST_ADD_TESTSPEC("TC_ebf70558e6ca");
    BCU_ASSERT_ARE_EQUAL(My_Add(10, 20), 30);
}

BCU_AUTO_TESTCASE(Test_rba_WdgAlv_version_check)
{
    BCU_TEST_ADD_TESTSPEC("TC_eb8cdc3be7e6");
    BCU_ASSERT_ARE_EQUAL(My_Add(10, 20), 30);
}

BCU_AUTO_TESTCASE(Test_rba_WdgAlv_container_config)
{
    BCU_TEST_ADD_TESTSPEC("TC_ca3800a22185");
    BCU_TEST_ADD_TESTSPEC("TC_bd8dcecc3df6");
    BCU_TEST_ADD_TESTSPEC("TC_44307a0eb85c");
    BCU_ASSERT_ARE_EQUAL(My_Add(10, 20), 30);
}

BCU_AUTO_TESTCASE(Test_rba_WdgAlv_validation)
{
    BCU_TEST_ADD_TESTSPEC("TC_1ef0c8b8d500");
    BCU_ASSERT_ARE_EQUAL(My_Add(10, 20), 30);
}


///////////////////////////////////////////////////////////////////////////////
// Example: TPT/MEX/XCP example of My_Add()

sint16 My_x_C;
sint16 My_y_C;
sint16 My_result;

void My_Add_Proc(void)
{
    My_result = My_Add(My_x_C, My_y_C);
}

void My_InitializeAddExample(void)
{
    Bcu_AddParameter_s16("My_x_C", Bidirectional, &My_x_C);
    Bcu_AddParameter_s16("My_y_C", Bidirectional, &My_y_C);
    Bcu_AddVariable_s16("My_result", Output, &My_result);

    Bcu_Scheduler_AddProcess(OS_10ms_Task, My_Add_Proc);
}

///////////////////////////////////////////////////////////////////////////////
// Example: TPT/MEX/XCP example of different data types

sint8 My_Int8;
sint8 My_Int8_C;
sint16 My_Int16;
sint16 My_Int16_C;
sint32 My_Int32;
sint32 My_Int32_C;
sint64 My_Int64;
sint64 My_Int64_C;

uint8 My_UInt8;
uint8 My_UInt8_C;
uint16 My_UInt16;
uint16 My_UInt16_C;
uint32 My_UInt32;
uint32 My_UInt32_C;
uint64 My_UInt64;
uint64 My_UInt64_C;

float My_Float32;
float My_Float32_C;
double My_Float64;
double My_Float64_C;

sint8 My_Int8A[10];
sint8 My_Int8A_C[10];
sint16 My_Int16A[10];
sint16 My_Int16A_C[10];
sint32 My_Int32A[10];
sint32 My_Int32A_C[10];
sint64 My_Int64A[10];
sint64 My_Int64A_C[10];

uint8 My_UInt8A[10];
uint8 My_UInt8A_C[10];
uint16 My_UInt16A[10];
uint16 My_UInt16A_C[10];
uint32 My_UInt32A[10];
uint32 My_UInt32A_C[10];
uint64 My_UInt64A[10];
uint64 My_UInt64A_C[10];

float My_Float32A[10];
float My_Float32A_C[10];
double My_Float64A[10];
double My_Float64A_C[10];

sint8 My_Int8Scaled;
sint8 My_Int8Scaled_C;
sint16 My_Int16Scaled;
sint16 My_Int16Scaled_C;
sint32 My_Int32Scaled;
sint32 My_Int32Scaled_C;
sint64 My_Int64Scaled;
sint64 My_Int64Scaled_C;

uint8 My_UInt8Scaled;
uint8 My_UInt8Scaled_C;
uint16 My_UInt16Scaled;
uint16 My_UInt16Scaled_C;
uint32 My_UInt32Scaled;
uint32 My_UInt32Scaled_C;
uint64 My_UInt64Scaled;
uint64 My_UInt64Scaled_C;

float My_Float32Scaled;
float My_Float32Scaled_C;
double My_Float64Scaled;
double My_Float64Scaled_C;

sint8 My_Int8AScaled[10];
sint8 My_Int8AScaled_C[10];
sint16 My_Int16AScaled[10];
sint16 My_Int16AScaled_C[10];
sint32 My_Int32AScaled[10];
sint32 My_Int32AScaled_C[10];
sint64 My_Int64AScaled[10];
sint64 My_Int64AScaled_C[10];

uint8 My_UInt8AScaled[10];
uint8 My_UInt8AScaled_C[10];
uint16 My_UInt16AScaled[10];
uint16 My_UInt16AScaled_C[10];
uint32 My_UInt32AScaled[10];
uint32 My_UInt32AScaled_C[10];
uint64 My_UInt64AScaled[10];
uint64 My_UInt64AScaled_C[10];

float My_Float32AScaled[10];
float My_Float32AScaled_C[10];
double My_Float64AScaled[10];
double My_Float64AScaled_C[10];

void My_Vars_Proc(void)
{
    My_Int8 = My_Int8_C + 1;
    My_Int16 = My_Int16_C + 1;
    My_Int32 = My_Int32_C + 1;
    My_Int64 = My_Int64_C + 1;

    My_UInt8 = My_UInt8_C + 1;
    My_UInt16 = My_UInt16_C + 1;
    My_UInt32 = My_UInt32_C + 1;
    My_UInt64 = My_UInt64_C + 1;

    My_Float32 = My_Float32_C + 1.0f;
    My_Float64 = My_Float64_C + 1.0;

    My_Int8A[0] = My_Int8A_C[0] + 1;
    My_Int16A[0] = My_Int16A_C[0] + 1;
    My_Int32A[0] = My_Int32A_C[0] + 1;
    My_Int64A[0] = My_Int64A_C[0] + 1;

    My_UInt8A[0] = My_UInt8A_C[0] + 1;
    My_UInt16A[0] = My_UInt16A_C[0] + 1;
    My_UInt32A[0] = My_UInt32A_C[0] + 1;
    My_UInt64A[0] = My_UInt64A_C[0] + 1;

    My_Float32A[0] = My_Float32A_C[0] + 1.0f;
    My_Float64A[0] = My_Float64A_C[0] + 1.0;

    My_Int8Scaled = My_Int8Scaled_C + 1;
    My_Int16Scaled = My_Int16Scaled_C + 1;
    My_Int32Scaled = My_Int32Scaled_C + 1;
    My_Int64Scaled = My_Int64Scaled_C + 1;

    My_UInt8Scaled = My_UInt8Scaled_C + 1;
    My_UInt16Scaled = My_UInt16Scaled_C + 1;
    My_UInt32Scaled = My_UInt32Scaled_C + 1;
    My_UInt64Scaled = My_UInt64Scaled_C + 1;

    My_Float32Scaled = My_Float32Scaled_C + 1.0f;
    My_Float64Scaled = My_Float64Scaled_C + 1.0;

    My_Int8AScaled[0] = My_Int8AScaled_C[0] + 1;
    My_Int16AScaled[0] = My_Int16AScaled_C[0] + 1;
    My_Int32AScaled[0] = My_Int32AScaled_C[0] + 1;
    My_Int64AScaled[0] = My_Int64AScaled_C[0] + 1;

    My_UInt8AScaled[0] = My_UInt8AScaled_C[0] + 1;
    My_UInt16AScaled[0] = My_UInt16AScaled_C[0] + 1;
    My_UInt32AScaled[0] = My_UInt32AScaled_C[0] + 1;
    My_UInt64AScaled[0] = My_UInt64AScaled_C[0] + 1;

    My_Float32AScaled[0] = My_Float32AScaled_C[0] + 1.0f;
    My_Float64AScaled[0] = My_Float64AScaled_C[0] + 1.0;
}

void My_InitializeVarsExample(void)
{
    Bcu_AddLinearCompuMethod("Times2_Vars", "%6.3", "-", 2, 0);

    Bcu_AddVariable_s8("My_Int8", Output, &My_Int8);
    Bcu_AddParameter_s8("My_Int8_C", Bidirectional, &My_Int8_C);
    Bcu_AddVariable_s16("My_Int16", Output, &My_Int16);
    Bcu_AddParameter_s16("My_Int16_C", Bidirectional, &My_Int16_C);
    Bcu_AddVariable_s32("My_Int32", Output, &My_Int32);
    Bcu_AddParameter_s32("My_Int32_C", Bidirectional, &My_Int32_C);
    Bcu_AddVariable_s64("My_Int64", Output, &My_Int64);
    Bcu_AddParameter_s64("My_Int64_C", Bidirectional, &My_Int64_C);

    Bcu_AddVariable_u8("My_UInt8", Output, &My_UInt8);
    Bcu_AddParameter_u8("My_UInt8_C", Bidirectional, &My_UInt8_C);
    Bcu_AddVariable_u16("My_UInt16", Output, &My_UInt16);
    Bcu_AddParameter_u16("My_UInt16_C", Bidirectional, &My_UInt16_C);
    Bcu_AddVariable_u32("My_UInt32", Output, &My_UInt32);
    Bcu_AddParameter_u32("My_UInt32_C", Bidirectional, &My_UInt32_C);
    Bcu_AddVariable_u64("My_UInt64", Output, &My_UInt64);
    Bcu_AddParameter_u64("My_UInt64_C", Bidirectional, &My_UInt64_C);

    Bcu_AddVariable_f32("My_Float32", Output, &My_Float32);
    Bcu_AddParameter_f32("My_Float32_C", Bidirectional, &My_Float32_C);
    Bcu_AddVariable_f64("My_Float64", Output, &My_Float64);
    Bcu_AddParameter_f64("My_Float64_C", Bidirectional, &My_Float64_C);

    Bcu_AddVariable_as8("My_Int8A", Output, My_Int8A, BCU_COUNTOF(My_Int8A));
    Bcu_AddParameter_as8("My_Int8A_C", Bidirectional, My_Int8A_C, BCU_COUNTOF(My_Int8A_C));
    Bcu_AddVariable_as16("My_Int16A", Output, My_Int16A, BCU_COUNTOF(My_Int16A));
    Bcu_AddParameter_as16("My_Int16A_C", Bidirectional, My_Int16A_C, BCU_COUNTOF(My_Int16A_C));
    Bcu_AddVariable_as32("My_Int32A", Output, My_Int32A, BCU_COUNTOF(My_Int32A));
    Bcu_AddParameter_as32("My_Int32A_C", Bidirectional, My_Int32A_C, BCU_COUNTOF(My_Int32A_C));
    Bcu_AddVariable_as64("My_Int64A", Output, My_Int64A, BCU_COUNTOF(My_Int64A));
    Bcu_AddParameter_as64("My_Int64A_C", Bidirectional, My_Int64A_C, BCU_COUNTOF(My_Int64A_C));

    Bcu_AddVariable_au8("My_UInt8A", Output, My_UInt8A, BCU_COUNTOF(My_UInt8A));
    Bcu_AddParameter_au8("My_UInt8A_C", Bidirectional, My_UInt8A_C, BCU_COUNTOF(My_UInt8A_C));
    Bcu_AddVariable_au16("My_UInt16A", Output, My_UInt16A, BCU_COUNTOF(My_UInt16A));
    Bcu_AddParameter_au16("My_UInt16A_C", Bidirectional, My_UInt16A_C, BCU_COUNTOF(My_UInt16A_C));
    Bcu_AddVariable_au32("My_UInt32A", Output, My_UInt32A, BCU_COUNTOF(My_UInt32A));
    Bcu_AddParameter_au32("My_UInt32A_C", Bidirectional, My_UInt32A_C, BCU_COUNTOF(My_UInt32A_C));
    Bcu_AddVariable_au64("My_UInt64A", Output, My_UInt64A, BCU_COUNTOF(My_UInt64A));
    Bcu_AddParameter_au64("My_UInt64A_C", Bidirectional, My_UInt64A_C, BCU_COUNTOF(My_UInt64A_C));

    Bcu_AddVariable_af32("My_Float32A", Output, My_Float32A, BCU_COUNTOF(My_Float32A));
    Bcu_AddParameter_af32("My_Float32A_C", Bidirectional, My_Float32A_C, BCU_COUNTOF(My_Float32A_C));
    Bcu_AddVariable_af64("My_Float64A", Output, My_Float64A, BCU_COUNTOF(My_Float64A));
    Bcu_AddParameter_af64("My_Float64A_C", Bidirectional, My_Float64A_C, BCU_COUNTOF(My_Float64A_C));

    Bcu_AddVariable_s8("My_Int8Scaled", Output, &My_Int8Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_s8("My_Int8Scaled_C", Bidirectional, &My_Int8Scaled_C)->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_s16("My_Int16Scaled", Output, &My_Int16Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_s16("My_Int16Scaled_C", Bidirectional, &My_Int16Scaled_C)->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_s32("My_Int32Scaled", Output, &My_Int32Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_s32("My_Int32Scaled_C", Bidirectional, &My_Int32Scaled_C)->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_s64("My_Int64Scaled", Output, &My_Int64Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_s64("My_Int64Scaled_C", Bidirectional, &My_Int64Scaled_C)->SetCompuMethod("Times2_Vars");

    Bcu_AddVariable_u8("My_UInt8Scaled", Output, &My_UInt8Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_u8("My_UInt8Scaled_C", Bidirectional, &My_UInt8Scaled_C)->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_u16("My_UInt16Scaled", Output, &My_UInt16Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_u16("My_UInt16Scaled_C", Bidirectional, &My_UInt16Scaled_C)->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_u32("My_UInt32Scaled", Output, &My_UInt32Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_u32("My_UInt32Scaled_C", Bidirectional, &My_UInt32Scaled_C)->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_u64("My_UInt64Scaled", Output, &My_UInt64Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_u64("My_UInt64Scaled_C", Bidirectional, &My_UInt64Scaled_C)->SetCompuMethod("Times2_Vars");

    Bcu_AddVariable_f32("My_Float32Scaled", Output, &My_Float32Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_f32("My_Float32Scaled_C", Bidirectional, &My_Float32Scaled_C)->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_f64("My_Float64Scaled", Output, &My_Float64Scaled)->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_f64("My_Float64Scaled_C", Bidirectional, &My_Float64Scaled_C)->SetCompuMethod("Times2_Vars");

    Bcu_AddVariable_as8("My_Int8AScaled", Output, My_Int8AScaled, BCU_COUNTOF(My_Int8AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_as8("My_Int8AScaled_C", Bidirectional, My_Int8AScaled_C, BCU_COUNTOF(My_Int8AScaled_C))->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_as16("My_Int16AScaled", Output, My_Int16AScaled, BCU_COUNTOF(My_Int16AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_as16("My_Int16AScaled_C", Bidirectional, My_Int16AScaled_C, BCU_COUNTOF(My_Int16AScaled_C))->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_as32("My_Int32AScaled", Output, My_Int32AScaled, BCU_COUNTOF(My_Int32AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_as32("My_Int32AScaled_C", Bidirectional, My_Int32AScaled_C, BCU_COUNTOF(My_Int32AScaled_C))->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_as64("My_Int64AScaled", Output, My_Int64AScaled, BCU_COUNTOF(My_Int64AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_as64("My_Int64AScaled_C", Bidirectional, My_Int64AScaled_C, BCU_COUNTOF(My_Int64AScaled_C))->SetCompuMethod("Times2_Vars");

    Bcu_AddVariable_au8("My_UInt8AScaled", Output, My_UInt8AScaled, BCU_COUNTOF(My_UInt8AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_au8("My_UInt8AScaled_C", Bidirectional, My_UInt8AScaled_C, BCU_COUNTOF(My_UInt8AScaled_C))->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_au16("My_UInt16AScaled", Output, My_UInt16AScaled, BCU_COUNTOF(My_UInt16AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_au16("My_UInt16AScaled_C", Bidirectional, My_UInt16AScaled_C, BCU_COUNTOF(My_UInt16AScaled_C))->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_au32("My_UInt32AScaled", Output, My_UInt32AScaled, BCU_COUNTOF(My_UInt32AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_au32("My_UInt32AScaled_C", Bidirectional, My_UInt32AScaled_C, BCU_COUNTOF(My_UInt32AScaled_C))->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_au64("My_UInt64AScaled", Output, My_UInt64AScaled, BCU_COUNTOF(My_UInt64AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_au64("My_UInt64AScaled_C", Bidirectional, My_UInt64AScaled_C, BCU_COUNTOF(My_UInt64AScaled_C))->SetCompuMethod("Times2_Vars");

    Bcu_AddVariable_af32("My_Float32AScaled", Output, My_Float32AScaled, BCU_COUNTOF(My_Float32AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_af32("My_Float32AScaled_C", Bidirectional, My_Float32AScaled_C, BCU_COUNTOF(My_Float32AScaled_C))->SetCompuMethod("Times2_Vars");
    Bcu_AddVariable_af64("My_Float64AScaled", Output, My_Float64AScaled, BCU_COUNTOF(My_Float64AScaled))->SetCompuMethod("Times2_Vars");
    Bcu_AddParameter_af64("My_Float64AScaled_C", Bidirectional, My_Float64AScaled_C, BCU_COUNTOF(My_Float64AScaled_C))->SetCompuMethod("Times2_Vars");

    Bcu_Scheduler_AddProcess(OS_10ms_Task, My_Vars_Proc);
}

///////////////////////////////////////////////////////////////////////////////
// Example: TPT/MEX/XCP example of a saw-tooth signal demo

sint16 My_nSawtoothMin10ms_C = 100;
sint16 My_nSawtoothMax10ms_C = 200;
sint16 My_nSawtooth10ms;

sint16 My_nSawtoothMinNSync_C = 300;
sint16 My_nSawtoothMaxNSync_C = 400;
sint16 My_nSawtoothNSync;

static sint16 CreateSawtoothSignal(sint16* state, sint16 min_value, sint16 max_value)
{
    *state += 1;
    if (*state > max_value)
    {
        *state = min_value;
    }

    return *state;
}

void My_SawtoothIni_Proc(void)
{
    My_nSawtooth10ms = 0;
    My_nSawtoothNSync = 0;
}

void My_Sawtooth10ms_Proc(void)
{
    static sint16 state = 0;
    My_nSawtooth10ms = CreateSawtoothSignal(&state, My_nSawtoothMin10ms_C, My_nSawtoothMax10ms_C);
}

void My_SawtoothNSync_Proc(void)
{
    static sint16 state = 0;
    My_nSawtoothNSync = CreateSawtoothSignal(&state, My_nSawtoothMinNSync_C, My_nSawtoothMaxNSync_C);
}

void My_InitializeSawtoothExample(void)
{
    Bcu_AddParameter_s16("My_nSawtoothMin10ms_C", Bidirectional, &My_nSawtoothMin10ms_C);
    Bcu_AddParameter_s16("My_nSawtoothMax10ms_C", Bidirectional, &My_nSawtoothMax10ms_C);
    Bcu_AddVariable_s16("My_nSawtooth10ms", Output, &My_nSawtooth10ms);

    Bcu_AddParameter_s16("My_nSawtoothMinNSync_C", Bidirectional, &My_nSawtoothMinNSync_C);
    Bcu_AddParameter_s16("My_nSawtoothMaxNSync_C", Bidirectional, &My_nSawtoothMaxNSync_C);
    Bcu_AddVariable_s16("My_nSawtoothNSync", Output, &My_nSawtoothNSync);

    Bcu_Scheduler_AddProcess(OS_Ini_Task, My_SawtoothIni_Proc);
    Bcu_Scheduler_AddProcess(OS_10ms_Task, My_Sawtooth10ms_Proc);
    Bcu_Scheduler_AddProcess(OS_SyncS1_Task, My_SawtoothNSync_Proc);
}

// [BCU-Example-End]

// [BCU-GeneratedCode-Start]
BCU_NO_INSTRUMENT_FUNCTION void My_InitializeAutoGeneratedCode(void)
{
    Bcu_SetInfo("rba_WdgAlv", "15.1.0");
}
// [BCU-GeneratedCode-End]

uint8 My_Epm_numCyl_C = 4; // Number of cylinders, used by the scheduler
sint16 My_Epm_nEng_C = 2400; // Current engine speed (1200rpm), used by the scheduler

BCU_NO_INSTRUMENT_FUNCTION void Bcu_Initialize(void)
{
    My_InitializeAutoGeneratedCode();

    // Uncomment the following line to disable run-time library checks
    // Bcu_EnableRuntimeChecks(RuntimeChecksNone);

    Bcu_AddLinearCompuMethod("My_EngN", "%6.3", "rpm", 2, 0);
    Bcu_AddParameter_u8("My_Epm_numCyl_C", Bidirectional, &My_Epm_numCyl_C);
    Bcu_AddParameter_s16("My_Epm_nEng_C", Bidirectional, &My_Epm_nEng_C)->SetCompuMethod("My_EngN");

    Bcu_Scheduler_AddProcess(OS_Ini_Task, SrvB_SWTmrInc_10ms_Ini);
    Bcu_Scheduler_AddProcess(OS_10ms_Task, SrvB_SWTmrInc_10ms_Proc);

    // [BCU-Example-Start]
    // Code inside this section will be deleted automatically. Do not edit.
    My_InitializeAddExample();
    My_InitializeVarsExample();
    My_InitializeSawtoothExample();
    // [BCU-Example-End]
}

BCU_NO_INSTRUMENT_FUNCTION void Bcu_Main(void)
{
    Bcu_Scheduler_SetEngineParameters(My_Epm_numCyl_C, Bcu_IntToPhys_s16_f32(My_Epm_nEng_C, "My_EngN"));
    Bcu_Scheduler_ExecuteStep(Bcu_GetCurrentTime());
}
