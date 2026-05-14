***********************************
Test Cases: rba_wdgdeadline_ut_spec
***********************************

##################
List of Test Cases
##################

.. needtable:: Overview of Test Cases
   :types: test_case
   :filter: docname == "rba_WdgDeadline/docs/src/test/testcase/rba_wdgdeadline_ut_spec"
   :style: table
   :columns: id, title, verified_artifact
   :sort: title


#############
Detailed View
#############

.. test_case:: Deadline monitoring of background task
   :id: TC_6065db8b124d
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_61a93edf2e3a
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_bg_task_test
   :comments: Test case is to check the Deadline monitoring functionality of a Background task using the generated API

   Description
   ===========
   Deadline monitoring of background task

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Design Identifier (Link to Design-Doc) : rba_WdgDeadline_Application0_Task0_Proc_Dsd
         * expected_result : WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present\(DET disabled\). moduleId == 255 instanceId == 216 apiId == 0x2 errorId == 0x10  2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_RunningCounterValue\[CPID\] = 0 \(The value of \'CPID\' is available in WdgM_PBcfg.C\) Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task0_Proc\(\) is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn\[SEID\].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_RunningCounterValue\[CPID\] = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task0_Proc\(\) is NOT hit 2. Check if WdgM_RunningCounterValue\[CPID\] = Fixed value
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC01

   .. test_step:: Deadline monitoring of background task
      :id: TSTEP_8eabe6f96329
      :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
      :action: 1. Set a SW breakpoint at the function definition "rba_WdgDeadline_Application0_Task0_Proc" (in corresponding Core) 2. Set a SW breakpoint at the function call "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task0_Proc (in corresponding Core) 3. Reset and run the SW till it hits the breakpoint at rba_WdgDeadline_Application0_Task0_Proc() For WdgM Global status is deactivated: 4. Set the value of the variable "WdgM_GlobalStatus" to 4   5. Run the SW from the breakpoint at rba_WdgDeadline_Application0_Task0_Proc() For Normal operation: Step1: Set the value of the variable WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 0  WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 Step2: Disable/Remove all the breakpoints Run the SW (Do not perform a reset) Local status is deactivated: a) Set the value of the variable : WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 4 b) Run the SW from the breakpoint at rba_WdgDeadline_Application0_Task0_Proc()
      :expected_result: WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present(DET disabled). moduleId == 255 instanceId == 216 apiId == 0x2 errorId == 0x10  2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_RunningCounterValue[CPID] = 0 (The value of \'CPID\' is available in WdgM_PBcfg.C) Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task0_Proc() is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_RunningCounterValue[CPID] = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task0_Proc() is NOT hit 2. Check if WdgM_RunningCounterValue[CPID] = Fixed value
      :post_condition: none


.. test_case:: Deadline monitoring of 1ms task
   :id: TC_1e418959d5dc
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_98937090bd4f
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_1ms_task_test
   :comments: Test case is to check the Deadline monitoring functionality of a 1ms task using the generated API

   Description
   ===========
   Deadline monitoring of 1ms task

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Design Identifier (Link to Design-Doc) : rba_WdgDeadline_Application0_Task1_Proc_Dsd
         * expected_result : WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present\(DET disabled\). moduleId == 255 instanceId == 216 apiId == 0x3 errorId == 0x10  2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_RunningCounterValue\[CPID\] = 0 \(The value of \'CPID\' is available in WdgM_PBcfg.C\) Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task1_Proc\(\) is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn\[SEID\].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_RunningCounterValue\[CPID\] = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task1_Proc\(\) is NOT hit 2. Check if WdgM_RunningCounterValue\[CPID\] = Fixed value
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC02

   .. test_step:: Deadline monitoring of 1ms task
      :id: TSTEP_2c491e93dd5a
      :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
      :action: 1. Set a SW breakpoint at the function definition "rba_WdgDeadline_Application0_Task1_Proc" (in corresponding Core) 2. Set a SW breakpoint at the function call "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task1_Proc (in corresponding Core) 3. Reset and run the SW till it hits the breakpoint at rba_WdgDeadline_Application0_Task1_Proc() For WdgM Global status is deactivated: 4. Set the value of the variable "WdgM_GlobalStatus" to 4   5. Run the SW from the breakpoint at rba_WdgDeadline_Application0_Task1_Proc() For Normal operation: Step1: Set the value of the variable WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 0  WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 Step2: Disable/Remove all the breakpoints Run the SW (Do not perform a reset) Local status is deactivated: a) Set the value of the variable : WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 4 b) Run the SW from the breakpoint at rba_WdgDeadline_Application0_Task1_Proc()
      :expected_result: WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present(DET disabled). moduleId == 255 instanceId == 216 apiId == 0x3 errorId == 0x10  2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_RunningCounterValue[CPID] = 0 (The value of \'CPID\' is available in WdgM_PBcfg.C) Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task1_Proc() is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_RunningCounterValue[CPID] = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task1_Proc() is NOT hit 2. Check if WdgM_RunningCounterValue[CPID] = Fixed value
      :post_condition: none


.. test_case:: Deadline monitoring of second background task
   :id: TC_b01dbaef1266
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_5c8bc47eae5e
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_2ms_task_test
   :comments: Test case is to check the Deadline monitoring functionality of a secong Bg task using the generated API

   Description
   ===========
   Deadline monitoring of second background task

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Design Identifier (Link to Design-Doc) : rba_WdgDeadline_Application0_Task3_Proc_dSD
         * expected_result : WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present\(DET disabled\). moduleId == 255 instanceId == 216 apiId == 0x5 errorId == 0x10  2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_RunningCounterValue\[CPID\] = 0 \(The value of \'CPID\' is available in WdgM_PBcfg.C\) Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task3_Proc\(\) is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn\[SEID\].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_RunningCounterValue\[CPID\] = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task3_Proc\(\) is NOT hit 2. Check if WdgM_RunningCounterValue\[CPID\] = Fixed value
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC03

   .. test_step:: Deadline monitoring of second background task
      :id: TSTEP_86fedba33104
      :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
      :action: 1. Set a SW breakpoint at the function definition "rba_WdgDeadline_Application0_Task3_Proc" (in corresponding Core) 2. Set a SW breakpoint at the function call "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task3_Proc (in corresponding Core) 3. Reset and run the SW till it hits the breakpoint at rba_WdgDeadline_Application0_Task3_Proc() For WdgM Global status is deactivated: 4. Set the value of the variable "WdgM_GlobalStatus" to 4   5. Run the SW from the breakpoint at rba_WdgDeadline_Application0_Task3_Proc() For Normal operation: Step1: Set the value of the variable WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 0  WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 Step2: Disable/Remove all the breakpoints Run the SW (Do not perform a reset) Local status is deactivated: a) Set the value of the variable : WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 4 b) Run the SW from the breakpoint at rba_WdgDeadline_Application0_Task3_Proc()
      :expected_result: WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present(DET disabled). moduleId == 255 instanceId == 216 apiId == 0x5 errorId == 0x10  2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_RunningCounterValue[CPID] = 0 (The value of \'CPID\' is available in WdgM_PBcfg.C) Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task3_Proc() is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_RunningCounterValue[CPID] = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_Application0_Task3_Proc() is NOT hit 2. Check if WdgM_RunningCounterValue[CPID] = Fixed value
      :post_condition: none


.. test_case:: Deadline monitoring of 10ms task
   :id: TC_c6c9d69997f4
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_55b864dbd5bc
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_10ms_task_test
   :comments: Test case is to check the Deadline monitoring functionality of a 10ms task using the generated API

   Description
   ===========
   Deadline monitoring of 10ms task

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Design Identifier (Link to Design-Doc) : rba_WdgDeadline_MainFunction_dSD
         * expected_result : WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present\(DET disabled\). moduleId == 255 instanceId == 216 apiId == 0x4 errorId == 0x10  2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_RunningCounterValue\[CPID\] = 0 \(The value of \'CPID\' is available in WdgM_PBcfg.C\) Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_MainFunction\(\) is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn\[SEID\].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_RunningCounterValue\[CPID\] = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_MainFunction\(\) is NOT hit 2. Check if WdgM_RunningCounterValue\[CPID\] = Fixed value
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC04

   .. test_step:: Deadline monitoring of 10ms task
      :id: TSTEP_aa0c743e1485
      :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
      :action: 1. Set a SW breakpoint at the function definition "rba_WdgDeadline_MainFunction" (in corresponding Core) 2. Set a SW breakpoint at the function call "WdgM_CheckpointReached" inside  rba_WdgDeadline_MainFunction (in corresponding Core) 3. Reset and run the SW till it hits the breakpoint at rba_WdgDeadline_MainFunction() For WdgM Global status is deactivated: 4. Set the value of the variable "WdgM_GlobalStatus" to 4   5. Run the SW from the breakpoint at rba_WdgDeadline_MainFunction() For Normal operation: Step1: Set the value of the variable WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 0  WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 Step2: Disable/Remove all the breakpoints Run the SW (Do not perform a reset) Local status is deactivated: a) Set the value of the variable : WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 4 b) Run the SW from the breakpoint at rba_WdgDeadline_MainFunction()
      :expected_result: WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present(DET disabled). moduleId == 255 instanceId == 216 apiId == 0x4 errorId == 0x10  2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_RunningCounterValue[CPID] = 0 (The value of \'CPID\' is available in WdgM_PBcfg.C) Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_MainFunction() is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_RunningCounterValue[CPID] = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgDeadline_MainFunction() is NOT hit 2. Check if WdgM_RunningCounterValue[CPID] = Fixed value
      :post_condition: none


.. test_case:: Mode switching functionality of WdgM
   :id: TC_9787826a61cd
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_55b864dbd5bc, DESIGN_071ab22f0f8d
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Mode switching functionality is enabled: 1. Configure the tag "Enable Set Mode functionality" as "True" 2. Execute the code generation, build the SW and flash the SW in the ECU Mode switching functionality is disabled: 1. Configure the tag "Enable Set Mode functionality" as "False" 2. Execute the code generation, build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_mode_switch_test
   :comments: Test for the Mode switching functionality

   Description
   ===========
   Mode switching functionality of WdgM

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Design Identifier (Link to Design-Doc) : rba_WdgDeadline_MainFunction_dSD rba_WdgDeadline_SetMode_dSD
         * expected_result : Mode switching functionality is enabled: 1. Check if the following is generated in rba_WdgDeadline_Cfg.h: \#define RBA_WDGDEADLINE_CFG_ENABLE_MODE_SWITCH  \(STD_ON\) 2. Check if the value of the variable "WdgM_Mode" is updated to 1 Mode switching functionality is disabled: Check if the macro RBA_WDGDEADLINE_CFG_ENABLE_MODE_SWITCH has the value 0 \(i.e., STD_OFF\)
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC05

   .. test_step:: Mode switching functionality of WdgM
      :id: TSTEP_bc84aa482464
      :pre_condition: Mode switching functionality is enabled: 1. Configure the tag "Enable Set Mode functionality" as "True" 2. Execute the code generation, build the SW and flash the SW in the ECU Mode switching functionality is disabled: 1. Configure the tag "Enable Set Mode functionality" as "False" 2. Execute the code generation, build the SW and flash the SW in the ECU
      :action: Mode switching functionality is enabled: 1. Set a SW breakpoint at the call of the function rba_WdgDeadline_MainFunction Interface if mode switching is enabled       For only Bg tasks:      Set breakpoint at the call of the function rba_WdgDeadline_SetMode() Interface if only Bg tasks are configured for monitoring. 2. Reset and run the SW till it hits the breakpoint at function 3. Set the value of the variable "WdgM_Mode" to 0 4. Run the SW from the breakpoint at function
      :expected_result: Mode switching functionality is enabled: 1. Check if the following is generated in rba_WdgDeadline_Cfg.h: #define RBA_WDGDEADLINE_CFG_ENABLE_MODE_SWITCH  (STD_ON) 2. Check if the value of the variable "WdgM_Mode" is updated to 1 Mode switching functionality is disabled: Check if the macro RBA_WDGDEADLINE_CFG_ENABLE_MODE_SWITCH has the value 0 (i.e., STD_OFF)
      :post_condition: none


.. test_case:: Checking the version information of rba_WdgDeadline module
   :id: TC_50b2a479f952
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_c7df8e118a48
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Version Information API is enabled and DET feature is enabled: 1) The pointer passed to the API is a NULL pointer:  a) Configure the tag "Version Information API" as "True" b) Configure the tag "Development error detection" as "True" c) Pass argument for rba_WdgDeadline_GetVersionInfo() with NULL_PTR as the function parameter d) Execute the code generation, build the SW and flash the SW in the ECU e) Reset and run the SW in the debugger 2) The pointer passed to the API is a valid pointer: Repeat the above step by Passing argument for rba_WdgDeadline_GetVersionInfo() with valid function parameter Version Information API is enabled and DET feature is disabled: The pointer passed to the API is a NULL pointer: Repeat the step mentioned in " Version Information API is enabled and DET feature is enabled" with only configuration changes "Development Error Detection" as False" Version Information API is disabled: 1. Configure the tag "Version Information API" in rba_WdgDeadline module as "False"  2. Execute the code generation, build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_version_check_test
   :comments: When the tag "Version Information API" is configured as "True", the API rba_WdgDeadline_GetVersionInfo() is generated which provides the version information of the rba_WdgDeadline module used in the SW. This information is provided via the pointer "xVersionInfoPtr_pst". Hence this pointer should not be a NULL pointer to get the version information. If the pointer is a NULL pointer and if DET is enabled, then the API will report a DET error.

   Description
   ===========
   Checking the version information of rba_WdgDeadline module

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Design Identifier (Link to Design-Doc) : rba_WdgDeadline_GetVersionInfo_Dsd
         * expected_result : Version Information API is enabled and DET feature is enabled: 1\) The pointer passed to the API is a NULL pointer  Check if DET error is reported by Deadline module with the following parameters: moduleId = 255 instanceId = 0 apiId = 0 errorId = 0x14 2\)The pointer passed to the API is a valid pointer  Check if no DET error is reported by Deadline module Check if if the version information of rba_WdgDeadline module is updated to the pointer elements correctly, as mentioned below:     vendorID = 6     moduleID = 255     sw_major_version = RBA_WDGDEADLINE_SW_MAJOR_VERSION     sw_minor_version = RBA_WDGDEADLINE_SW_MINOR_VERSION     sw_patch_version = RBA_WDGDEADLINE_SW_PATCH_VERSION NOTE: Check the values of the above macros manually in rba_WdgDeadline_Cfg.h and then compare. Version Information API is enabled and DET feature is disabled: The pointer passed to the API is a NULL pointer: Check if no DET error is reported by Deadline module When the Version Information API is disabled: Check if the macro RBA_WDGDEADLINE_CFG_VERSION_INFO_API has the value 0 \(i.e., STD_OFF\)
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC06

   .. test_step:: Checking the version information of rba_WdgDeadline module
      :id: TSTEP_84938f477f52
      :pre_condition: Version Information API is enabled and DET feature is enabled: 1) The pointer passed to the API is a NULL pointer:  a) Configure the tag "Version Information API" as "True" b) Configure the tag "Development error detection" as "True" c) Pass argument for rba_WdgDeadline_GetVersionInfo() with NULL_PTR as the function parameter d) Execute the code generation, build the SW and flash the SW in the ECU e) Reset and run the SW in the debugger 2) The pointer passed to the API is a valid pointer: Repeat the above step by Passing argument for rba_WdgDeadline_GetVersionInfo() with valid function parameter Version Information API is enabled and DET feature is disabled: The pointer passed to the API is a NULL pointer: Repeat the step mentioned in " Version Information API is enabled and DET feature is enabled" with only configuration changes "Development Error Detection" as False" Version Information API is disabled: 1. Configure the tag "Version Information API" in rba_WdgDeadline module as "False"  2. Execute the code generation, build the SW and flash the SW in the ECU
      :action: Call the function rba_WdgDeadline_GetVersionInfo() in any cyclic task
      :expected_result: Version Information API is enabled and DET feature is enabled: 1) The pointer passed to the API is a NULL pointer  Check if DET error is reported by Deadline module with the following parameters: moduleId = 255 instanceId = 0 apiId = 0 errorId = 0x14 2)The pointer passed to the API is a valid pointer  Check if no DET error is reported by Deadline module Check if if the version information of rba_WdgDeadline module is updated to the pointer elements correctly, as mentioned below:     vendorID = 6     moduleID = 255     sw_major_version = RBA_WDGDEADLINE_SW_MAJOR_VERSION     sw_minor_version = RBA_WDGDEADLINE_SW_MINOR_VERSION     sw_patch_version = RBA_WDGDEADLINE_SW_PATCH_VERSION NOTE: Check the values of the above macros manually in rba_WdgDeadline_Cfg.h and then compare. Version Information API is enabled and DET feature is disabled: The pointer passed to the API is a NULL pointer: Check if no DET error is reported by Deadline module When the Version Information API is disabled: Check if the macro RBA_WDGDEADLINE_CFG_VERSION_INFO_API has the value 0 (i.e., STD_OFF)
      :post_condition: none


.. test_case:: Checks for the configuration containers of rba_WdgDeadline module
   :id: TC_1784a203d65c
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_071ab22f0f8d, DESIGN_61a93edf2e3a, DESIGN_98937090bd4f, DESIGN_55b864dbd5bc
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: When "Main Task Container Reference" is configured: -Configure the tag <Main Task Container Reference> under the BSW partition. -Configure a 10ms,1ms and Bg task monitoring containers in Deadline -Refer the background tasks configured in "Background Task Container Reference". When "Main Task Container Reference" is not configured  1.Configure a 10ms & 1ms task monitoring container in Deadline    2.Mode switch functionality :             a)   Mode switch functionality is disabled: Configure Enable Mode Switch as "False"              b)  Mode switch functionality is enabled: Configure Enable Mode Switch as "True" 3. Delete the tag <Main Task Container Reference> under the BSW partition. When "Main Task Container Reference" is not configured and combination of BG and other tasks are configured : -Configure a 10ms,1ms and Bg tasks monitoring containers in Deadline -Refer the background tasks configured in "Background Task Container Reference". -Delete the tag <Main Task Container Reference> under the BSW partition. When "Main Task Container Reference" is not configured and only BG  tasks are configured: -Configure only a Bg tasks monitoring containers in Deadline -Refer the background tasks configured in "Background Task Container Reference". -Delete the tag <Main Task Container Reference> under the BSW partition.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_config_check_test
   :comments: Test case is to check the validation of the contents of the various configuration tags

   Description
   ===========
   Checks for the configuration containers of rba_WdgDeadline module

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Design Identifier (Link to Design-Doc) : rba_WdgDeadline_SetMode_dSD, rba_WdgDeadline_Application0_Task0_Proc_dSD, rba_WdgDeadline_Application0_Task1_Proc_dSD, rba_WdgDeadline_MainFunction_dSD, rba_WdgDeadline_Application0_Task4_Proc, rba_WdgDeadline_Application0_Task3_Proc, rba_WdgDeadline_Application0_Task5_Proc, rba_WdgDeadline_SetMode_dSD
         * expected_result : The validation should pass without any error. When "Main Task Container Reference" is not configured and the Mode switch functionality is enabled: The validation should abort with the following error message: Error: Configure the tag: \'rba_WdgDeadlineMainTaskRef\'. The tag cannot be empty when \'Enable Mode Switch\' is enabled. When "Main Task Container Reference" is not configured and combination of BG and other tasks are configured : The validation should abort with the following error message: Error: Configure the tag: \'rba_WdgDeadlineMainTaskRef\'. The tag cannot be empty when the Background tasks are configured under Base software partion.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC7.1

   .. test_step:: Checks for the configuration containers of rba_WdgDeadline module
      :id: TSTEP_c62aba71e202
      :pre_condition: When "Main Task Container Reference" is configured: -Configure the tag <Main Task Container Reference> under the BSW partition. -Configure a 10ms,1ms and Bg task monitoring containers in Deadline -Refer the background tasks configured in "Background Task Container Reference". When "Main Task Container Reference" is not configured  1.Configure a 10ms & 1ms task monitoring container in Deadline    2.Mode switch functionality :             a)   Mode switch functionality is disabled: Configure Enable Mode Switch as "False"              b)  Mode switch functionality is enabled: Configure Enable Mode Switch as "True" 3. Delete the tag <Main Task Container Reference> under the BSW partition. When "Main Task Container Reference" is not configured and combination of BG and other tasks are configured : -Configure a 10ms,1ms and Bg tasks monitoring containers in Deadline -Refer the background tasks configured in "Background Task Container Reference". -Delete the tag <Main Task Container Reference> under the BSW partition. When "Main Task Container Reference" is not configured and only BG  tasks are configured: -Configure only a Bg tasks monitoring containers in Deadline -Refer the background tasks configured in "Background Task Container Reference". -Delete the tag <Main Task Container Reference> under the BSW partition.
      :action: Perform partial build for the processor action: 'rba_WdgDeadline_Validate' on Build Control view
      :expected_result: The validation should pass without any error. When "Main Task Container Reference" is not configured and the Mode switch functionality is enabled: The validation should abort with the following error message: Error: Configure the tag: \'rba_WdgDeadlineMainTaskRef\'. The tag cannot be empty when \'Enable Mode Switch\' is enabled. When "Main Task Container Reference" is not configured and combination of BG and other tasks are configured : The validation should abort with the following error message: Error: Configure the tag: \'rba_WdgDeadlineMainTaskRef\'. The tag cannot be empty when the Background tasks are configured under Base software partion.
      :post_condition: none


.. test_case:: Checks for the configuration containers of rba_WdgDeadline module
   :id: TC_0a613947233f
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_071ab22f0f8d, DESIGN_61a93edf2e3a, DESIGN_98937090bd4f, DESIGN_55b864dbd5bc, DESIGN_071ab22f0f8d
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: When "Background Task Container Reference" is configured and BG task monitoring containers are configured: -Configure a BSW partition under rba_WdgDeadlineConfigSet container -Under the BSW partition created, configure five task monitoring containers, as below: Container 1: Shortname : rba_WdgDeadlineMonitoringTask_Locked_Bg Task Period : 0.0 Container 2: Shortname : rba_WdgDeadlineMonitoringTask_Performance_Bg Task Period : 0.0 Container 3: Shortname : rba_WdgDeadlineMonitoringTask_Peripheral_Bg Task Period : 0.0 Container 4: Shortname : rba_WdgDeadlineMonitoringTask_Locked_1ms Task Period : 0.001 Container 5: Shortname : rba_WdgDeadlineMonitoringTask_Locked_10ms Task Period : 0.01 -Configure the tag <Background Task Container Reference> for all the Bg task monitoring containers created under the BSW partition, as shown below: Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Locked_Bg Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Performance_Bg Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Peripheral_Bg When "Background Task Container Reference" is not configured for at least one of the BG task monitoring containers configured: Repeat the above step with "Background Task Container Reference" is not configured When a wrong "Background Task Container Reference" is configured: Under the BSW partition created, configure five task monitoring containers, as shown below: Container 1: Shortname : rba_WdgDeadlineMonitoringTask_Locked_Bg Task Period : 0.0 Container 2: Shortname : rba_WdgDeadlineMonitoringTask_Performance_Bg Task Period : 0.0 Container 3: Shortname : rba_WdgDeadlineMonitoringTask_Peripheral_Bg Task Period : 0.0 Container 4: Shortname : rba_WdgDeadlineMonitoringTask_Locked_1ms Task Period : 0.001 Container 5: Shortname : rba_WdgDeadlineMonitoringTask_Locked_10ms Task Period : 0.01 -Configure the tag <Background Task Container Reference> for all the Bg task monitoring containers created under the BSW partition, as shown below: Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Locked_Bg Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Performance_Bg Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Locked_1ms hen "Background Task Container Reference" and also BG task monitoring containers are not configured under BSW partition: Under the BSW partition created, don\'t configure any task monitoring container with task periods configured as 0.0. Delete all the tags <Background Task Container Reference> under the BSW partition. When "Background Task Container Reference" is configured but BG task monitoring containers are not configured: Under the BSW partition created, configure two task monitoring containers, as shown below: Container 1: Shortname : rba_WdgDeadlineMonitoringTask_Locked_1ms Task Period : 0.001 Container 2: Shortname : rba_WdgDeadlineMonitoringTask_Locked_10ms Task Period : 0.01 Configure the tag <Background Task Container Reference> as shown below. Background Task Container Reference :  rba_WdgDeadlineMonitoringTask_Locked_1ms
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_config_check_test
   :comments: Test case is to check the validation of the contents of the various configuration tags

   Description
   ===========


   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Design Identifier (Link to Design-Doc) : vrba_WdgDeadline_SetMode_dSD, rba_WdgDeadline_Application0_Task0_Proc_dSD, rba_WdgDeadline_Application0_Task1_Proc_dSD, rba_WdgDeadline_MainFunction_dSD, rba_WdgDeadline_Application0_Task4_Proc, rba_WdgDeadline_Application0_Task3_Proc, rba_WdgDeadline_Application0_Task5_Proc, rba_WdgDeadline_SetMode_dSD
         * expected_result : The validation should pass without any error.  When "Background Task Container Reference" is not configured for at least one of the BG task monitoring containers configured: The validation should break with the following error message: ERROR: Please configure the tag \<Bg task container Reference\> for all the Bg task monitoring containers configured under the BSW partition. When a wrong "Background Task Container Reference" is configured:The validation should break with the following error message: ERROR: Please configure the tag \<Bg task container Reference\> for all the Bg task monitoring containers configured under the BSW partition.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC7.2

   .. test_step:: Checks for the configuration containers of rba_WdgDeadline module
      :id: TSTEP_ccc4413bdc2b
      :pre_condition: When "Background Task Container Reference" is configured and BG task monitoring containers are configured: -Configure a BSW partition under rba_WdgDeadlineConfigSet container -Under the BSW partition created, configure five task monitoring containers, as below: Container 1: Shortname : rba_WdgDeadlineMonitoringTask_Locked_Bg Task Period : 0.0 Container 2: Shortname : rba_WdgDeadlineMonitoringTask_Performance_Bg Task Period : 0.0 Container 3: Shortname : rba_WdgDeadlineMonitoringTask_Peripheral_Bg Task Period : 0.0 Container 4: Shortname : rba_WdgDeadlineMonitoringTask_Locked_1ms Task Period : 0.001 Container 5: Shortname : rba_WdgDeadlineMonitoringTask_Locked_10ms Task Period : 0.01 -Configure the tag <Background Task Container Reference> for all the Bg task monitoring containers created under the BSW partition, as shown below: Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Locked_Bg Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Performance_Bg Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Peripheral_Bg When "Background Task Container Reference" is not configured for at least one of the BG task monitoring containers configured: Repeat the above step with "Background Task Container Reference" is not configured When a wrong "Background Task Container Reference" is configured: Under the BSW partition created, configure five task monitoring containers, as shown below: Container 1: Shortname : rba_WdgDeadlineMonitoringTask_Locked_Bg Task Period : 0.0 Container 2: Shortname : rba_WdgDeadlineMonitoringTask_Performance_Bg Task Period : 0.0 Container 3: Shortname : rba_WdgDeadlineMonitoringTask_Peripheral_Bg Task Period : 0.0 Container 4: Shortname : rba_WdgDeadlineMonitoringTask_Locked_1ms Task Period : 0.001 Container 5: Shortname : rba_WdgDeadlineMonitoringTask_Locked_10ms Task Period : 0.01 -Configure the tag <Background Task Container Reference> for all the Bg task monitoring containers created under the BSW partition, as shown below: Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Locked_Bg Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Performance_Bg Background Task Container Reference : rba_WdgDeadlineMonitoringTask_Locked_1ms hen "Background Task Container Reference" and also BG task monitoring containers are not configured under BSW partition: Under the BSW partition created, don\'t configure any task monitoring container with task periods configured as 0.0. Delete all the tags <Background Task Container Reference> under the BSW partition. When "Background Task Container Reference" is configured but BG task monitoring containers are not configured: Under the BSW partition created, configure two task monitoring containers, as shown below: Container 1: Shortname : rba_WdgDeadlineMonitoringTask_Locked_1ms Task Period : 0.001 Container 2: Shortname : rba_WdgDeadlineMonitoringTask_Locked_10ms Task Period : 0.01 Configure the tag <Background Task Container Reference> as shown below. Background Task Container Reference :  rba_WdgDeadlineMonitoringTask_Locked_1ms
      :action: Perform partial build for the processor action: 'rba_WdgDeadline_Validate' on Build Control view
      :expected_result: The validation should pass without any error.  When "Background Task Container Reference" is not configured for at least one of the BG task monitoring containers configured: The validation should break with the following error message: ERROR: Please configure the tag <Bg task container Reference> for all the Bg task monitoring containers configured under the BSW partition. When a wrong "Background Task Container Reference" is configured:The validation should break with the following error message: ERROR: Please configure the tag <Bg task container Reference> for all the Bg task monitoring containers configured under the BSW partition.
      :post_condition: none


.. test_case:: Checks for the configuration containers of rba_WdgDeadline module
   :id: TC_7043c734e550
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_071ab22f0f8d, DESIGN_61a93edf2e3a, DESIGN_98937090bd4f, DESIGN_55b864dbd5bc
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: When Set Mode functionality enabled: Configure the tag "rba_WdgDeadlineEnableModeSwitch" as "True" under the General container Step1: Configure the tag "Mode Reference from WdgM" Step2: Delete the tag "Mode Reference from WdgM" from the General container When Set Mode functionality disabled: Configure the tag "rba_WdgDeadlineEnableModeSwitch" as "False" under the General container Step1:Delete the tag "Mode Reference from WdgM" from the General container Step2:Configure the tag "Mode Reference from WdgM" as "Run" mode from WdgM.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_config_check_test
   :comments: Test case is to check the validation of the contents of the various configuration tags

   Description
   ===========


   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Design Identifier (Link to Design-Doc) : rba_WdgDeadline_SetMode_dSD, rba_WdgDeadline_Application0_Task0_Proc_dSD, rba_WdgDeadline_Application0_Task1_Proc_dSD, rba_WdgDeadline_MainFunction_dSD, rba_WdgDeadline_Application0_Task4_Proc, rba_WdgDeadline_Application0_Task3_Proc, rba_WdgDeadline_Application0_Task5_Proc, rba_WdgDeadline_SetMode_dSD
         * expected_result : When Set Mode functionality enabled: Step1: The validation should pass without any error. Step2: The validation should break with the following error message: ERROR Enable Mode Switch \<rba_WdgDeadlineEnableModeSwitch\> is configured as 'True', please Configure Mode Reference from WdgM \<rba_WdgDeadlineWdgMModeRef\>. When Set Mode functionality disabled: The validation should pass without any error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC7.3

   .. test_step:: Checks for the configuration containers of rba_WdgDeadline module
      :id: TSTEP_139c0b1fb1c4
      :pre_condition: When Set Mode functionality enabled: Configure the tag "rba_WdgDeadlineEnableModeSwitch" as "True" under the General container Step1: Configure the tag "Mode Reference from WdgM" Step2: Delete the tag "Mode Reference from WdgM" from the General container When Set Mode functionality disabled: Configure the tag "rba_WdgDeadlineEnableModeSwitch" as "False" under the General container Step1:Delete the tag "Mode Reference from WdgM" from the General container Step2:Configure the tag "Mode Reference from WdgM" as "Run" mode from WdgM.
      :action: Perform partial build for the processor action: 'rba_WdgDeadline_Validate' on Build Control view
      :expected_result: When Set Mode functionality enabled: Step1: The validation should pass without any error. Step2: The validation should break with the following error message: ERROR Enable Mode Switch <rba_WdgDeadlineEnableModeSwitch> is configured as 'True', please Configure Mode Reference from WdgM <rba_WdgDeadlineWdgMModeRef>. When Set Mode functionality disabled: The validation should pass without any error.
      :post_condition: none


.. test_case:: Validation of the RBA_WDGDEADLINE_TEST macro
   :id: TC_308ef12896f9
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_f1e1c96129f6
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Perform the BCT build
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_macro_validation_test
   :comments: Test case is to check the validation of the macro

   Description
   ===========

   .. test_step:: Validation of the RBA_WDGDEADLINE_TEST macro
      :id: TSTEP_44a0c9176774
      :pre_condition: Perform the BCT build
      :action: check the macro value of RBA_WDGDEADLINE_TEST in rba_WdgDeadline_Cfg.h
      :expected_result: If the macro value is 0, rba_WdgDeadline_Test code part is disabled in rba_WdgDeadline_Cfg.c.If the macro value is 1, rba_WdgDeadline_Test code part is enabled in rba_WdgDeadline_Cfg.c
      :post_condition: none
