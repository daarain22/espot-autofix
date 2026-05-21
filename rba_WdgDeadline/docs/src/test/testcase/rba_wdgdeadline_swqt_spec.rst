*************************************
Test Cases: rba_wdgdeadline_swqt_spec
*************************************

##################
List of Test Cases
##################

.. needtable:: Overview of Test Cases
   :types: test_case
   :filter: docname == "rba_WdgDeadline/docs/src/test/testcase/rba_wdgdeadline_swqt_spec"
   :style: table
   :columns: id, title, verified_artifact
   :sort: title


#############
Detailed View
#############

.. test_case:: Deadline monitoring of the OS tasks
   :id: TC_981997aad698
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_b335198105b3, SWREQ_b911a01812af, SWREQ_3463d6b8ee6a, SWREQ_efedf6e0b91e
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Configure Deadline monitoring for OS tasks (1ms,10ms and Bg task) 2. Build the Software and Flash to ECU 3. Reset and run the software
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_os_task_monitoring_test.pkg
   :comments: none

   Description
   ===========

   Deadline monitoring of the OS tasks

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Requirement ID (Link to DOORS) : PS-58ba6_3236 PS-58ba6_3237 PS-58ba6_3239 PS-58ba6_3242
         * expected_result : Verify the Local status and the corresponding running counter value of WdgM
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC01

   .. test_step::  Deadline monitoring of the OS tasks
      :id: TSTEP_17a78a596121
      :pre_condition: 1. Configure Deadline monitoring for OS tasks (1ms,10ms and Bg task) 2. Build the Software and Flash to ECU 3. Reset and run the software
      :action: Call the generated Deadline monitoring APIs in corresponding OS tasks
      :expected_result: Verify the Local status and the corresponding running counter value of WdgM
      :post_condition: none


.. test_case:: Check for Process API and checkpoint (CPID) generation
   :id: TC_b9475aa7edd1
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_63a3040ec636, SWREQ_f1e1873624fa, SWREQ_00796c161f97, SWREQ_17563aea534a
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Configure Deadline monitoring for OS tasks (1ms,10ms and Bg task) 2. Build the Software and Flash to ECU 3. Reset and run the software
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_check_api_test.pkg
   :comments: none

   Description
   ===========
   Check for Process API and checkpoint \(CPID\) generation

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Requirement ID (Link to DOORS) : PS-58ba6_3246 PS-58ba6_3245 PS-58ba6_3253 PS-58ba6_2857
         * expected_result : 1. Check CPID assigned for corresponding task monitoring containers 2. Check Process APIs are generated for the corresponding checkpoints present in the task container Ex: rba_WdgDeadline_Application0_Task\[Y\]_Proc\(\) where \[Y\] \-\- Task number 3.Verify the check point reached API is called and the WdgM running counter values are updated accordingly
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC02

   .. test_step:: Check for Process API and checkpoint \(CPID\) generation
      :id: TSTEP_c7f713defd14
      :pre_condition: 1. Configure Deadline monitoring for OS tasks (1ms,10ms and Bg task) 2. Build the Software and Flash to ECU 3. Reset and run the software
      :action: Call the Deadline monitoring APIs
      :expected_result: 1. Check CPID assigned for corresponding task monitoring containers 2. Check Process APIs are generated for the corresponding checkpoints present in the task container Ex: rba_WdgDeadline_Application0_Task[Y]_Proc() where [Y] -- Task number 3.Verify the check point reached API is called and the WdgM running counter values are updated accordingly
      :post_condition: none


.. test_case:: Mode switching functionality
   :id: TC_2a466d502360
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_3498a1d1c3de, SWREQ_49adf74f63fc, SWREQ_0d10b82fa92c, SWREQ_c05193badecc, SWREQ_a4401f23d0da
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the tag "Enable Set Mode functionality"( True or False) For only Bg tasks: Configure Deadline monitoring for only background tasks
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_mode_switching_test.pkg
   :comments: none

   Description
   ===========
   Mode switching functionality

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Requirement ID (Link to DOORS) : PS-58ba6_3244 PS-58ba6_3252 PS-58ba6_3254 PS-58ba6_2951 PS-58ba6_3256
         * expected_result : Verify the mode value before and after the start of OS cyclic tasks
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC03

   .. test_step:: Mode switching functionality
      :id: TSTEP_211c7af7fcdf
      :pre_condition: Configure the tag "Enable Set Mode functionality"( True or False) For only Bg tasks: Configure Deadline monitoring for only background tasks
      :action: Call rba_WdgDeadline_MainFunction Interface if mode switching is enabled  For only Bg tasks: Call rba_WdgDeadline_SetMode() Interface if only Bg tasks are configured for monitoring.
      :expected_result: Verify the mode value before and after the start of OS cyclic tasks
      :post_condition: none


.. test_case:: rba_WdgDeadline Version Information
   :id: TC_99e121e5416b
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_393693e8d0ed, SWREQ_b4600a69707e
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Configure the tag "Version Information API" as "True" 2. Configure the tag "Development error detection" as "True"
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_version_check_test.pkg
   :comments: none

   Description
   ===========
   rba_WdgDeadline Version Information

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Requirement ID (Link to DOORS) : PS-58ba6_3251 PS-58ba6_2952
         * expected_result : Verify the version information returned by the function when valid arguments are passed.
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC04

   .. test_step:: rba_WdgDeadline Version Information
      :id: TSTEP_b0aef61da67e
      :pre_condition: 1. Configure the tag "Version Information API" as "True" 2. Configure the tag "Development error detection" as "True"
      :action: Call rba_WdgDeadline_GetVersionInfo Interface
      :expected_result: Verify the version information returned by the function when valid arguments are passed.
      :post_condition: none


.. test_case:: Validation of DET errors
   :id: TC_1d2cb925a3d1
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_9ca7916af593, SWREQ_d081fcfa5681, SWREQ_abdfa554cefe, SWREQ_5cb9cac30115
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the tag "Development error detection" as "True"
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_DET_validation_test.pkg
   :comments: none

   Description
   ===========
   Validation of DET errors

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgDeadline
         * Requirement ID (Link to DOORS) : PS-58ba6_2927 PS-58ba6_2926 PS-58ba6_2929 PS-58ba6_2930
         * expected_result : 1. Verify the generated DET macro is set to "STD_ON" 2. Check DET error is reported in DET error buffer
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC05

   .. test_step:: Validation of DET errors
      :id: TSTEP_1796271da191
      :pre_condition: Configure the tag "Development error detection" as "True"
      :action: Step1 : Call Deadline monitoring APIs before the Watchdog Manager initialization Step2 : Call Version Info Api with invalid/NULL pointer
      :expected_result: 1. Verify the generated DET macro is set to "STD_ON" 2. Check DET error is reported in DET error buffer
      :post_condition: none

.. test_case:: Validation of the RBA_WDGDEADLINE_TEST macro
   :id: TC_06d92e87385e
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_0d10b82fa92c
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Validation of the RBA_WDGDEADLINE_TEST macro
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgdeadline_macro_validation_test.pkg
   :comments: Test case is to check the validation of the macro

   Description
   ===========

   .. test_step:: Validation of the RBA_WDGDEADLINE_TEST macro
      :id: TSTEP_06d92e87385e
      :pre_condition: Perform the BCT build
      :action: check the macro value of RBA_WDGDEADLINE_TEST in rba_WdgDeadline_Cfg.h
      :expected_result: If the macro value is 0, rba_WdgDeadline_Test code part is disabled in rba_WdgDeadline_Cfg.c.If the macro value is 1, rba_WdgDeadline_Test code part is enabled in rba_WdgDeadline_Cfg.c
      :post_condition: none
