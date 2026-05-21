******************************
Test Cases: rba_wdgalv_ut_spec
******************************

##################
List of Test Cases
##################

.. needtable:: Overview of Test Cases
   :types: test_case
   :filter: docname == "rba_WdgAlv/docs/src/test/testcase/rba_wdgalv_ut_spec"
   :style: table
   :columns: id, title, verified_artifact
   :sort: title


#############
Detailed View
#############

.. test_case:: Alive monitoring of background task
   :id: TC_84d330393f8e
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_a189bd6ed052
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
   :testscript: Test_rba_WdgAlv
   :comments: Test case to check the functionality Alive monitoring of Bg task :rba_WdgAlv_Bg_SEID[x]_Proc()

   Description
   ===========
   Alive monitoring of background task


   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Design Identifier (Link to Design-Doc) : rba_WdgAlv_Bg_SEID0_Proc_Dsd
         * expected_result : WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present\(DET disabled\). moduleId == 255 instanceId == 212 apiId == RBA_WDGALV_BG_SEID\[x\]_PROC_APIID errorId == 0x10 where \'RBA_WDGALV_BG_SEID\[x\]_PROC_APIID\' is the API\-ID generated for Bg proc in rba_WdgAlv_Cfg.h \(\[x\] \-\> SEID\) 2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_SupervisedEntityDyn\[SEID\].IndividualAliveUpdateCtr = 0 Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_Bg_SEID\[x\]_Proc\(\) is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn\[SEID\].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_SupervisedEntityDyn\[SEID\].IndividualAliveUpdateCtr = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_Bg_SEID\[x\]_Proc\(\) is NOT hit 2. Check if WdgM_SupervisedEntityDyn\[SEID\].IndividualAliveUpdateCtr = Fixed value
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC01

   .. test_step:: Alive monitoring of background task
      :id: TSTEP_c0053dc1c0f0
      :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
      :action: 1. Set a SW breakpoint at the function definition "rba_WdgAlv_Bg_SEID[x]_Proc" (in corresponding Core) 2. Set a SW breakpoint at the function call "WdgM_CheckpointReached" inside  rba_WdgAlv_Bg_SEID[x]_Proc (in corresponding Core) 3. Reset and run the SW till it hits the breakpoint at rba_WdgAlv_Bg_SEID[x]_Proc() For WdgM Global status is deactivated: 4. Set the value of the variable "WdgM_GlobalStatus" to 4   5. Run the SW from the breakpoint at rba_WdgAlv_Bg_SEID[x]_Proc() For Normal operation: Step1: Set the value of the variable WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 0  WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 Step2: Disable/Remove all the breakpoints Run the SW (Do not perform a reset) Local status is deactivated: a) Set the value of the variable : WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 4 b) Run the SW from the breakpoint at rba_WdgAlv_Bg_SEID[x]_Proc()
      :expected_result: WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present(DET disabled). moduleId == 255 instanceId == 212 apiId == RBA_WDGALV_BG_SEID[x]_PROC_APIID errorId == 0x10 where \'RBA_WDGALV_BG_SEID[x]_PROC_APIID\' is the API-ID generated for Bg proc in rba_WdgAlv_Cfg.h ([x] -> SEID) 2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_SupervisedEntityDyn[SEID].IndividualAliveUpdateCtr = 0 Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_Bg_SEID[x]_Proc() is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_SupervisedEntityDyn[SEID].IndividualAliveUpdateCtr = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_Bg_SEID[x]_Proc() is NOT hit 2. Check if WdgM_SupervisedEntityDyn[SEID].IndividualAliveUpdateCtr = Fixed value
      :post_condition: none


.. test_case:: Alive monitoring of 1ms task
   :id: TC_913ecdabf100
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_50b7f2ce58e1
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
   :testscript: Test_rba_WdgAlv_alv_1ms
   :comments: Test case to check the functionality Alive monitoring of 1ms task :rba_WdgAlv_1ms_SEID[x]_Proc()

   Description
   ===========
   Alive monitoring of 1ms task

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Design Identifier (Link to Design-Doc) : rba_WdgAlv_1ms_SEID1_Proc_Dsd
         * expected_result : WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present\(DET disabled\). moduleId == 255 instanceId == 212 apiId == RBA_WDGALV_1MS_SEID\[x\]_PROC_APIID errorId == 0x10 where \'RBA_WDGALV_1MS_SEID\[x\]_PROC_APIID\' is the API\-ID generated for 1ms proc in rba_WdgAlv_Cfg.h \(\[x\] \-\> SEID\) 2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_SupervisedEntityDyn\[SEID\].IndividualAliveUpdateCtr = 0 Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_1ms_SEID\[x\]_Proc\(\) is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn\[SEID\].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_SupervisedEntityDyn\[SEID\].IndividualAliveUpdateCtr = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_1ms_SEID\[x\]_Proc\(\) is NOT hit 2. Check if WdgM_SupervisedEntityDyn\[SEID\].IndividualAliveUpdateCtr = Fixed value
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC02

   .. test_step:: Alive monitoring of 1ms task
      :id: TSTEP_9c779ac700f1
      :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
      :action: 1. Set a SW breakpoint at the function definition "rba_WdgAlv_1ms_SEID[x]_Proc" (in corresponding Core) 2. Set a SW breakpoint at the function call "WdgM_CheckpointReached" inside  rba_WdgAlv_1ms_SEID[x]_Proc (in corresponding Core) 3. Reset and run the SW till it hits the breakpoint at rba_WdgAlv_1ms_SEID[x]_Proc() For WdgM Global status is deactivated: 4. Set the value of the variable "WdgM_GlobalStatus" to 4   5. Run the SW from the breakpoint at rba_WdgAlv_1ms_SEID[x]_Proc() For Normal operation: Step1: Set the value of the variable WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 0  WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 Step2: Disable/Remove all the breakpoints Run the SW (Do not perform a reset) Local status is deactivated: a) Set the value of the variable : WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 4 b) Run the SW from the breakpoint at rba_WdgAlv_1ms_SEID[x]_Proc()
      :expected_result: WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present(DET disabled). moduleId == 255 instanceId == 212 apiId == RBA_WDGALV_1MS_SEID[x]_PROC_APIID errorId == 0x10 where \'RBA_WDGALV_1MS_SEID[x]_PROC_APIID\' is the API-ID generated for 1ms proc in rba_WdgAlv_Cfg.h ([x] -> SEID) 2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_SupervisedEntityDyn[SEID].IndividualAliveUpdateCtr = 0 Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_1ms_SEID[x]_Proc() is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_SupervisedEntityDyn[SEID].IndividualAliveUpdateCtr = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_1ms_SEID[x]_Proc() is NOT hit 2. Check if WdgM_SupervisedEntityDyn[SEID].IndividualAliveUpdateCtr = Fixed value
      :post_condition: none


.. test_case:: Alive monitoring of 10ms task
   :id: TC_41372ce563ae
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_d6deba58744b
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
   :testscript: Test_rba_WdgAlv_alv_10ms
   :comments: Test case to check the functionality Alive monitoring of 10ms task :rba_WdgAlv_10ms_SEID[x]_Proc()

   Description
   ===========
   Alive monitoring of 10ms task

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Design Identifier (Link to Design-Doc) : rba_WdgAlv_10ms_SEID2_Proc_Dsd
         * expected_result : WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present\(DET disabled\). moduleId == 255 instanceId == 212 apiId == RBA_WDGALV_10MS_SEID\[x\]_PROC_APIID errorId == 0x10 where \'RBA_WDGALV_10MS_SEID\[x\]_PROC_APIID\' is the API\-ID generated for 10ms proc in rba_WdgAlv_Cfg.h \(\[x\] \-\> SEID\) 2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_SupervisedEntityDyn\[SEID\].IndividualAliveUpdateCtr = 0 Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_10ms_SEID\[x\]_Proc\(\) is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn\[SEID\].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st\-\>FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_SupervisedEntityDyn\[SEID\].IndividualAliveUpdateCtr = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_10ms_SEID\[x\]_Proc\(\) is NOT hit 2. Check if WdgM_SupervisedEntityDyn\[SEID\].IndividualAliveUpdateCtr = Fixed value
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC03

   .. test_step:: Alive monitoring of 10ms task
      :id: TSTEP_a494b3643dbd
      :pre_condition: WdgM Global status is deactivated: 1. Configure the tag "Development Error Detection" a) "True" for enabling the DET functionality b) "False" for disabling the DET functionality 2. Execute the code generation, build the SW and flash the SW in the ECU Normal operation/Local status is deactivated: Build the SW and flash the SW in the ECU
      :action: 1. Set a SW breakpoint at the function definition "rba_WdgAlv_10ms_SEID[x]_Proc" (in corresponding Core) 2. Set a SW breakpoint at the function call "WdgM_CheckpointReached" inside  rba_WdgAlv_10ms_SEID[x]_Proc (in corresponding Core) 3. Reset and run the SW till it hits the breakpoint at rba_WdgAlv_10ms_SEID[x]_Proc() For WdgM Global status is deactivated: 4. Set the value of the variable "WdgM_GlobalStatus" to 4   5. Run the SW from the breakpoint at rba_WdgAlv_10ms_SEID[x]_Proc() For Normal operation: Step1: Set the value of the variable WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 0  WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 Step2: Disable/Remove all the breakpoints Run the SW (Do not perform a reset) Local status is deactivated: a) Set the value of the variable : WdgM_GlobalStatus = 0 WdgM_SupervisedEntityDyn[SEID].OldLocalStatus = 4 b) Run the SW from the breakpoint at rba_WdgAlv_10ms_SEID[x]_Proc()
      :expected_result: WdgM Global status is deactivated: 1. Check following parameters should be present in the DET error buffer if DET is enabled, otherwise following parameter should not be present(DET disabled). moduleId == 255 instanceId == 212 apiId == RBA_WDGALV_10MS_SEID[x]_PROC_APIID errorId == 0x10 where \'RBA_WDGALV_10MS_SEID[x]_PROC_APIID\' is the API-ID generated for 10ms proc in rba_WdgAlv_Cfg.h ([x] -> SEID) 2. Check if the breakpoint at "WdgM_CheckpointReached" is not hit 3. Check if WdgM_SupervisedEntityDyn[SEID].IndividualAliveUpdateCtr = 0 Normal operation: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_10ms_SEID[x]_Proc() is hit Step2: Check the values of the following variables: 1. WdgM_GlobalStatus = 0 2. WdgM_SupervisedEntityDyn[SEID].NewLocalStatus = 0 3. WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredSupervisedEntityId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredCheckpointId_t = 255     WdgM_Rb_FirstExpiredEntityInfo_st->FirstElapsedCounterValue = 0     WdgM_Rb_FirstExpiredEntityInfo_st->FirstExpiredLocation_t = 0 4. WdgM_MainFunction_Cnt_u32 = Incrementing values 5. WdgM_SupervisedEntityDyn[SEID].IndividualAliveUpdateCtr = Incrementing values Local status is deactivated: 1. Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  rba_WdgAlv_10ms_SEID[x]_Proc() is NOT hit 2. Check if WdgM_SupervisedEntityDyn[SEID].IndividualAliveUpdateCtr = Fixed value
      :post_condition: none


.. test_case:: Mode switching functionality of WdgM
   :id: TC_ebf70558e6ca
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_99b88ded5caf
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
   :testscript: Test_rba_WdgAlv_mode_switch
   :comments: Test for the functionality of the API rba_WdgAlv_SetMode()

   Description
   ===========
   Mode switching functionality of WdgM

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Design Identifier (Link to Design-Doc) : rba_WdgAlv_SetMode_Dsd
         * expected_result : Mode switching functionality is enabled: 1. Check if the following is generated in rba_WdgAlv_Cfg.h: \#define RBA_WDGALV_SETMODE_APIID  \(0x1\) 2. Check if the value of the variable "WdgM_Mode" is updated to 1 Mode switching functionality is disabled: Check if the macro RBA_WDGALV_CFG_ENABLE_SETMODE has the value 0 \(i.e., STD_OFF\)
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC04

   .. test_step:: Mode switching functionality of WdgM
      :id: TSTEP_b25486454015
      :pre_condition: Mode switching functionality is enabled: 1. Configure the tag "Enable Set Mode functionality" as "True" 2. Execute the code generation, build the SW and flash the SW in the ECU Mode switching functionality is disabled: 1. Configure the tag "Enable Set Mode functionality" as "False" 2. Execute the code generation, build the SW and flash the SW in the ECU
      :action: Mode switching functionality is enabled: 1. Set a SW breakpoint at the call of the function rba_WdgAlv_SetMode() (in corresponding Core) 2. Reset and run the SW till it hits the breakpoint at rba_WdgAlv_SetMode() 3. Set the value of the variable "WdgM_Mode" to 0 4. Run the SW from the breakpoint at rba_WdgAlv_SetMode()
      :expected_result: Mode switching functionality is enabled: 1. Check if the following is generated in rba_WdgAlv_Cfg.h: #define RBA_WDGALV_SETMODE_APIID  (0x1) 2. Check if the value of the variable "WdgM_Mode" is updated to 1 Mode switching functionality is disabled: Check if the macro RBA_WDGALV_CFG_ENABLE_SETMODE has the value 0 (i.e., STD_OFF)
      :post_condition: none


.. test_case:: Checking the version information of rba_WdgAlv module
   :id: TC_eb8cdc3be7e6
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_97b8bbd4a06c
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Version Information API is enabled and DET feature is enabled: 1) The pointer passed to the API is a NULL pointer:  a) Configure the tag "Version Information API" as "True" b) Configure the tag "Development error detection" as "True" c) Pass argument for rba_WdgAlv_GetVersionInfo() with NULL_PTR as the function parameter d) Execute the code generation, build the SW and flash the SW in the ECU e) Reset and run the SW in the debugger 2) The pointer passed to the API is a valid pointer: Repeat the above step by Passing argument for rba_WdgAlv_GetVersionInfo() with valid function parameter Version Information API is enabled and DET feature is disabled: The pointer passed to the API is a NULL pointer: Repeat the step mentioned in " Version Information API is enabled and DET feature is enabled" with only configuration changes "Development Error Detection" as False" Version Information API is disabled: 1. Configure the tag "Version Information API" in rba_WdgAlv module as "False"  2. Execute the code generation, build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: Test_rba_WdgAlv_version_check
   :comments: When the tag "Version Information API" is configured as "True", the API rba_WdgAlv_GetVersionInfo() is generated which provides the version information of the rba_WdgAlv module used in the SW. This information is provided via the pointer "xVersionInfoPtr_pst". Hence this pointer should not be a NULL pointer to get the version information. If the pointer is a NULL pointer and if DET is enabled, then the API will report a DET error.

   Description
   ===========
   Checking the version information of rba_WdgAlv module

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Design Identifier (Link to Design-Doc) : rba_WdgAlv_GetVersionInfo_dSD
         * expected_result : Version Information API is enabled and DET feature is enabled: 1\) The pointer passed to the API is a NULL pointer  Check if DET error is reported by Alv module with the following parameters: moduleId = 255 instanceId = 212 apiId = 0 errorId = 0x14 2\)The pointer passed to the API is a valid pointer  Check if no DET error is reported by Alv module Check if if the version information of rba_WdgAlv module is updated to the pointer elements correctly, as mentioned below:     vendorID = 6     moduleID = 255     sw_major_version = RBA_WDGALV_SW_MAJOR_VERSION     sw_minor_version = RBA_WDGALV_SW_MINOR_VERSION     sw_patch_version = RBA_WDGALV_SW_PATCH_VERSION NOTE: Check the values of the above macros manually in rba_WdgAlv.h and then compare. Version Information API is enabled and DET feature is disabled: The pointer passed to the API is a NULL pointer: Check if no DET error is reported by Alv module When the Version Information API is disabled: Check if the macro RBA_WDGALV_CFG_VERSION_INFO_API has the value 0 \(i.e., STD_OFF\)
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC05

   .. test_step:: Checking the version information of rba_WdgAlv module
      :id: TSTEP_a276895d1924
      :pre_condition: Version Information API is enabled and DET feature is enabled: 1) The pointer passed to the API is a NULL pointer:  a) Configure the tag "Version Information API" as "True" b) Configure the tag "Development error detection" as "True" c) Pass argument for rba_WdgAlv_GetVersionInfo() with NULL_PTR as the function parameter d) Execute the code generation, build the SW and flash the SW in the ECU e) Reset and run the SW in the debugger 2) The pointer passed to the API is a valid pointer: Repeat the above step by Passing argument for rba_WdgAlv_GetVersionInfo() with valid function parameter Version Information API is enabled and DET feature is disabled: The pointer passed to the API is a NULL pointer: Repeat the step mentioned in " Version Information API is enabled and DET feature is enabled" with only configuration changes "Development Error Detection" as False" Version Information API is disabled: 1. Configure the tag "Version Information API" in rba_WdgAlv module as "False"  2. Execute the code generation, build the SW and flash the SW in the ECU
      :action: Call the function rba_WdgAlv_GetVersionInfo() in any cyclic task
      :expected_result: Version Information API is enabled and DET feature is enabled: 1) The pointer passed to the API is a NULL pointer  Check if DET error is reported by Alv module with the following parameters: moduleId = 255 instanceId = 212 apiId = 0 errorId = 0x14 2)The pointer passed to the API is a valid pointer  Check if no DET error is reported by Alv module Check if if the version information of rba_WdgAlv module is updated to the pointer elements correctly, as mentioned below:     vendorID = 6     moduleID = 255     sw_major_version = RBA_WDGALV_SW_MAJOR_VERSION     sw_minor_version = RBA_WDGALV_SW_MINOR_VERSION     sw_patch_version = RBA_WDGALV_SW_PATCH_VERSION NOTE: Check the values of the above macros manually in rba_WdgAlv.h and then compare. Version Information API is enabled and DET feature is disabled: The pointer passed to the API is a NULL pointer: Check if no DET error is reported by Alv module When the Version Information API is disabled: Check if the macro RBA_WDGALV_CFG_VERSION_INFO_API has the value 0 (i.e., STD_OFF)
      :post_condition: none


.. test_case:: Checks for the configuration containers of rba_WdgAlv module
   :id: TC_44307a0eb85c
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_50b7f2ce58e1, DESIGN_a189bd6ed052, DESIGN_99b88ded5caf,DESIGN_d6deba58744b
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: When Set Mode functionality enabled: Configure the tag "Enable Set Mode functionality" as "True" under the General container Step1: Configure the tag "Mode Reference from WdgM" Step2: Delete the tag "Mode Reference from WdgM" from the General container When Set Mode functionality disabled: Configure the tag "Enable Set Mode functionality" as "False" under the General container Delete the tag "Mode Reference from WdgM" from the General container Validation of the Task Monitoring container and its configuration tags: Step1: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE2 in WdgM) Step2: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE2 in WdgM)
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: Test_rba_WdgAlv_container_config
   :comments: Test case is to check the validation of the contents of the various configuration tags

   Description
   ===========
   Checks for the configuration containers of rba_WdgAlv module

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Design Identifier (Link to Design-Doc) : rba_WdgAlv_10ms_SEID2_Proc, rba_WdgAlv_1ms_SEID1_Proc_dSD, rba_WdgAlv_Bg_SEID0_Proc_dSD, rba_WdgAlv_SetMode_dSD
         * expected_result : When Set Mode functionality enabled: Step1: The validation should pass without any error. Step2: The validation should abort with the following error message: ERROR: The tag 'Mode Reference from WdgM' is not configured. It is required to configure this tag if 'Enable SetMode functionality' is configured as 'True' When Set Mode functionality disabled: The validation should pass without any error. Validation of the Task Monitoring container and its configuration tags: The validation should pass without any error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC6.1

   .. test_step:: Checks for the configuration containers of rba_WdgAlv module
      :id: TSTEP_60dcb50494ea
      :pre_condition: When Set Mode functionality enabled: Configure the tag "Enable Set Mode functionality" as "True" under the General container Step1: Configure the tag "Mode Reference from WdgM" Step2: Delete the tag "Mode Reference from WdgM" from the General container When Set Mode functionality disabled: Configure the tag "Enable Set Mode functionality" as "False" under the General container Delete the tag "Mode Reference from WdgM" from the General container Validation of the Task Monitoring container and its configuration tags: Step1: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE2 in WdgM) Step2: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE2 in WdgM)
      :action: Perform partial build for the processor action: 'rba_WdgAlv_Validate' on Build Control view
      :expected_result: When Set Mode functionality enabled: Step1: The validation should pass without any error. Step2: The validation should abort with the following error message: ERROR: The tag 'Mode Reference from WdgM' is not configured. It is required to configure this tag if 'Enable SetMode functionality' is configured as 'True' When Set Mode functionality disabled: The validation should pass without any error. Validation of the Task Monitoring container and its configuration tags: The validation should pass without any error.
      :post_condition: none


.. test_case:: Checks for the configuration containers of rba_WdgAlv module
   :id: TC_bd8dcecc3df6
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_50b7f2ce58e1, DESIGN_a189bd6ed052, DESIGN_99b88ded5caf,DESIGN_d6deba58744b
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: When "Task Monitoring Container" is repeated : Step1: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Step2: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.01 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE1 in WdgM) When different task periods refer to the checkpoint of the same SE and there are no repeated task monitoring containers: Step1: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Step2: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE1 in WdgM)
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: Test_rba_WdgAlv_container_config
   :comments: Test case is to check the validation of the contents of the various configuration tags

   Description
   ===========


   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Design Identifier (Link to Design-Doc) : rba_WdgAlv_10ms_SEID2_Proc, rba_WdgAlv_1ms_SEID1_Proc_dSD, rba_WdgAlv_Bg_SEID0_Proc_dSD, rba_WdgAlv_SetMode_dSD
         * expected_result : When "Task Monitoring Container" is repeated : Step1: The validation should abort with the following error message: ERROR: The combination of Task Period and Checkpoint Reference configured under Task Monitoring container  are repeated\(\[ \[0.001, SE1\], \[0.001, SE1\] \]\).Please configure unique \[Task Period, Checkpoint Reference from WdgM\]" Step2: The validation should abort with the following error message: ERROR: The combination of Task Period and Checkpoint Reference configured under Task Monitoring container  are repeated\(\[ \[0.01, SE1\], \[0.01, SE1\] \]\).Please configure unique \[Task Period, Checkpoint Reference from WdgM\]" When different task periods refer to the checkpoint of the same SE and there are no repeated task monitoring containers: The validation should abort with the following error message: ERROR: Two or more task periods configured in the Task Monitoring containers are referring to Checkpoint of the same supervised entity in WdgM\(\[SE1, SE1\]\). Please provide the checkpoint references from unique supervised entities if the task periods are different"
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC6.2

   .. test_step:: Checks for the configuration containers of rba_WdgAlv module
      :id: TSTEP_c06fce0bcf23
      :pre_condition: When "Task Monitoring Container" is repeated : Step1: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Step2: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.01 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE1 in WdgM) When different task periods refer to the checkpoint of the same SE and there are no repeated task monitoring containers: Step1: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Step2: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE1 in WdgM)
      :action: Perform partial build for the processor action: 'rba_WdgAlv_Validate' on Build Control view
      :expected_result: When "Task Monitoring Container" is repeated : Step1: The validation should abort with the following error message: ERROR: The combination of Task Period and Checkpoint Reference configured under Task Monitoring container  are repeated([ [0.001, SE1], [0.001, SE1] ]).Please configure unique [Task Period, Checkpoint Reference from WdgM]" Step2: The validation should abort with the following error message: ERROR: The combination of Task Period and Checkpoint Reference configured under Task Monitoring container  are repeated([ [0.01, SE1], [0.01, SE1] ]).Please configure unique [Task Period, Checkpoint Reference from WdgM]" When different task periods refer to the checkpoint of the same SE and there are no repeated task monitoring containers: The validation should abort with the following error message: ERROR: Two or more task periods configured in the Task Monitoring containers are referring to Checkpoint of the same supervised entity in WdgM([SE1, SE1]). Please provide the checkpoint references from unique supervised entities if the task periods are different"
      :post_condition: none


.. test_case:: Checks for the configuration containers of rba_WdgAlv module
   :id: TC_ca3800a22185
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_50b7f2ce58e1, DESIGN_a189bd6ed052, DESIGN_99b88ded5caf,DESIGN_d6deba58744b
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: When same task periods refer to the checkpoint of the different SE and there are no repeated task monitoring containers:  Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.001 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE2 in WdgM) When different task periods refer to the checkpoint of the same SE and also there are some repeated task monitoring containers : Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 3: Task Period = 0.01 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) When different task periods refer to the checkpoint of the same SE and also there are some repeated task monitoring containers: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE2 in WdgM) Task Monitoring container 3: Task Period = 0.01 Checkpoint reference from WdgM: CP3 (configured under the supervised entity SE3 in WdgM)
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: Test_rba_WdgAlv_container_config
   :comments: Test case is to check the validation of the contents of the various configuration tags

   Description
   ===========


   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Design Identifier (Link to Design-Doc) : rba_WdgAlv_10ms_SEID2_Proc, rba_WdgAlv_1ms_SEID1_Proc_dSD, rba_WdgAlv_Bg_SEID0_Proc_dSD, rba_WdgAlv_SetMode_dSD
         * expected_result : When same task periods refer to the checkpoint of the different SE and there are no repeated task monitoring containers:  The validation should pass without any errors When different task periods refer to the checkpoint of the same SE and also there are some repeated task monitoring containers : The validation should abort with the following error messages: ERROR: The combination of Task Period and Checkpoint Reference configured under Task Monitoring container  are repeated\(\[ \[0.001, SE1\], \[0.01, SE1\], \[0.01, SE1\] \]\).Please configure unique \[Task Period, Checkpoint Reference from WdgM\]" ERROR: Two or more task periods configured in the Task Monitoring containers are referring to Checkpoint of the same supervised entity in WdgM\(\[SE1, SE1, SE1\]\). Please provide the checkpoint references from unique supervised entities if the task periods are different" When different task periods refer to the checkpoint of the same SE and also there are some repeated task monitoring containers: The validation should pass without any errors
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC6.3

   .. test_step:: Checks for the configuration containers of rba_WdgAlv module
      :id: TSTEP_eed0315ffe4a
      :pre_condition: When same task periods refer to the checkpoint of the different SE and there are no repeated task monitoring containers:  Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.001 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE2 in WdgM) When different task periods refer to the checkpoint of the same SE and also there are some repeated task monitoring containers : Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 3: Task Period = 0.01 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) When different task periods refer to the checkpoint of the same SE and also there are some repeated task monitoring containers: Configure the following task monitoring containers: Task Monitoring container 1: Task Period = 0.001 Checkpoint reference from WdgM: CP1 (configured under the supervised entity SE1 in WdgM) Task Monitoring container 2: Task Period = 0.01 Checkpoint reference from WdgM: CP2 (configured under the supervised entity SE2 in WdgM) Task Monitoring container 3: Task Period = 0.01 Checkpoint reference from WdgM: CP3 (configured under the supervised entity SE3 in WdgM)
      :action: Perform partial build for the processor action: 'rba_WdgAlv_Validate' on Build Control view
      :expected_result: When same task periods refer to the checkpoint of the different SE and there are no repeated task monitoring containers:  The validation should pass without any errors When different task periods refer to the checkpoint of the same SE and also there are some repeated task monitoring containers : The validation should abort with the following error messages: ERROR: The combination of Task Period and Checkpoint Reference configured under Task Monitoring container  are repeated([ [0.001, SE1], [0.01, SE1], [0.01, SE1] ]).Please configure unique [Task Period, Checkpoint Reference from WdgM]" ERROR: Two or more task periods configured in the Task Monitoring containers are referring to Checkpoint of the same supervised entity in WdgM([SE1, SE1, SE1]). Please provide the checkpoint references from unique supervised entities if the task periods are different" When different task periods refer to the checkpoint of the same SE and also there are some repeated task monitoring containers: The validation should pass without any errors
      :post_condition: none


.. test_case:: Validation of the RBA_WDGALV_TEST macro
   :id: TC_1ef0c8b8d500
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_112ef85afc29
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
   :testscript: Test_rba_WdgAlv_validation
   :comments: Test case is to check the validation of the macro

   Description
   ===========

   .. test_step:: Validation of the RBA_WDGALV_TEST macro
      :id: TSTEP_1ef0c8b8d500
      :pre_condition: Perform the BCT build
      :action: check the macro value of RBA_WDGALV_TEST in rba_WdgAlv_Cfg.h
      :expected_result: If the macro value is 0, rba_WdgAlv_Test code part is disabled in rba_WdgAlv_Cfg.c.If the macro value is 1, rba_WdgAlv_Test code part is enabled in rba_WdgAlv_Cfg.c
      :post_condition: none
