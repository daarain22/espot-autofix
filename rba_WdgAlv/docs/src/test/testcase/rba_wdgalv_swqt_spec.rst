********************************
Test Cases: rba_wdgalv_swqt_spec
********************************

##################
List of Test Cases
##################

.. needtable:: Overview of Test Cases
   :types: test_case
   :filter: docname == "rba_WdgAlv/docs/src/test/testcase/rba_wdgalv_swqt_spec"
   :style: table
   :columns: id, title, verified_artifact
   :sort: title


#############
Detailed View
#############

.. test_case:: Alive monitoring of the OS tasks
   :id: TC_f6ae0b833c4a
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_1df50b340797, SWREQ_04883b19ee67, SWREQ_fb0cd906f0b5, SWREQ_a09148ded61b
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Configure Alive monitoring for OS tasks (1ms,10ms and Bg task) 2. Build the Software and Flash to ECU 3. Reset and run the software
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgalv_alv_os_monitoring_test.pkg
   :comments: none

   Description
   ===========

   Alive monitoring of the OS tasks

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Requirement ID (Link to DOORS) : PS-88781_52 PS-88781_53 PS-88781_54 PS-88781_57
         * expected_result : Verify the Local status and the corresponding Alive update counter value of WdgM
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC01

   .. test_step:: Alive monitoring of the OS tasks
      :id: TSTEP_aa9aba622810
      :pre_condition: 1. Configure Alive monitoring for OS tasks (1ms,10ms and Bg task) 2. Build the Software and Flash to ECU 3. Reset and run the software
      :action: Call the generated alive monitoring APIs in corresponding OS tasks
      :expected_result: Verify the Local status and the corresponding Alive update counter value of WdgM
      :post_condition: none


.. test_case:: Check for Process API and checkpoint (CPID) generation
   :id: TC_6030ca0f651d
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_314d17e42dc6, SWREQ_7d7cc705baea, SWREQ_efd6c126dbc5, SWREQ_eae68c0913c3
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Configure Alive monitoring for OS tasks (1ms,10ms and Bg task) 2. Build the Software and Flash to ECU 3. Reset and run the software
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgalv_chk_process_api_test.pkg
   :comments: none

   Description
   ===========
   Check for Process API and checkpoint \(CPID\) generation

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Requirement ID (Link to DOORS) : PS-88781_59 PS-88781_60 PS-88781_63 PS-88781_79
         * expected_result :  1. Check CPID assigned for corresponding task monitoring containers 2. Check Process APIs are generated for the corresponding checkpoints present in the task container Ex: rba_WdgAlv\_[taskname\]_SEID[x\]_Proc() where: [taskname] - Name of the task to be monitored and [\] - Supervised Entity ID configured in WdgM for the corresponding task. 3.Verify the check point reached API of WdgM is called and the WdgM running counter value and corresponding Alive update counter values are updated accordingly
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC02

   .. test_step:: Check for Process API and checkpoint \(CPID\) generation
      :id: TSTEP_e15409adcc0a
      :pre_condition: 1. Configure Alive monitoring for OS tasks (1ms,10ms and Bg task) 2. Build the Software and Flash to ECU 3. Reset and run the software
      :action: Call the alive monitoring APIs
      :expected_result: 1. Check CPID assigned for corresponding task monitoring containers 2. Check Process APIs are generated for the corresponding checkpoints present in the task container Ex: rba_WdgAlv\_[taskname]_SEID[x\]_Proc() where: [taskname] - Name of the task to be monitored and [x] - Supervised Entity ID configured in WdgM for the corresponding task. 3.Verify the check point reached API of WdgM is called and the WdgM running counter value and corresponding Alive update counter values are updated accordingly
      :post_condition: none


.. test_case:: Mode switching functionality
   :id: TC_97711e042c32
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_537c105783bc, SWREQ_1462e917c01d, SWREQ_c8e3955cad9a
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the tag "Enable Set Mode functionality"( True or False)
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgalv_alv_mode_switching_test.pkg
   :comments: none

   Description
   ===========
   Mode switching functionality

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Requirement ID (Link to DOORS) : PS-88781_58 PS-88781_64 PS-88781_81
         * expected_result : Verify the mode value before and after the start of OS cyclic tasks
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC03

   .. test_step:: Mode switching functionality
      :id: TSTEP_19465c8cd9d5
      :pre_condition: Configure the tag "Enable Set Mode functionality"( True or False)
      :action: Call rba_WdgAlv_SetMode Interface if mode switching is enabled
      :expected_result: Verify the mode value before and after the start of OS cyclic tasks
      :post_condition: none


.. test_case:: rba_WdgAlv Version Information
   :id: TC_0f9396a38f3d
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_a2b18a0cecd3, SWREQ_e612078527b9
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
   :testscript: rba_wdgalv_alv_version_check_test.pkg
   :comments: none

   Description
   ===========
   rba_WdgAlv Version Information

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Requirement ID (Link to DOORS) : PS-88781_62 PS-88781_76
         * expected_result : Verify the version information returned by the function when valid arguments are passed.
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC04

   .. test_step:: rba_WdgAlv Version Information
      :id: TSTEP_56fe36db7c0e
      :pre_condition: 1. Configure the tag "Version Information API" as "True" 2. Configure the tag "Development error detection" as "True"
      :action: Call rba_WdgAlv_GetVersionInfo Interface
      :expected_result: Verify the version information returned by the function when valid arguments are passed.
      :post_condition: none


.. test_case:: Validation of DET errors
   :id: TC_b65e0e8ae10d
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_a9ae6c267834, SWREQ_638d9f09d6d8, SWREQ_347f6f31796c, SWREQ_5d4b915f8b24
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
   :testscript: rba_wdgalv_alv_val_DET_test.pkg
   :comments: none

   Description
   ===========
   Validation of DET errors

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgAlv
         * Requirement ID (Link to DOORS) : PS-88781_66 PS-88781_67 PS-88781_69 PS-88781_71
         * expected_result : 1. Verify the generated DET macro is set to "STD_ON" 2. Check DET error is reported in DET error buffer
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC05

   .. test_step:: Validation of DET errors
      :id: TSTEP_5a1c5b6cd91b
      :pre_condition: Configure the tag "Development error detection" as "True"
      :action: Step1 : Call alive monitoring APIs before the Watchdog Manager initialization Step2 : Call Version Info Api with invalid/NULL pointer
      :expected_result: 1. Verify the generated DET macro is set to "STD_ON" 2. Check DET error is reported in DET error buffer
      :post_condition: none


      .. test_case:: Validation of MACRO
         :id: TC_2e2d0544f00a
         :creator: Nandhini Rajarathinam (MS/EES2-PS)
         :testgoal: none
         :verified_artifact: SWREQ_1462e917c01d
         :execution_time: none
         :execution_type: Automation
         :applied_test_method: Error Guessing
         :test_environment: PiL
         :test_phase: Software Qualification Test
         :pre_condition: Validation of the RBA_WDGALV_TEST macro
         :post_condition: none
         :constants: none
         :parameters: none
         :testscript: TC_02_SwqtDummy.pkg
         :variables: none
         :comments: Test case is to check the validation of the macro

         Description
         ===========

         .. test_step:: Validation of the RBA_WDGALV_TEST macro
            :id: TSTEP_2e2d0544f00a
            :pre_condition: Perform the BCT build
            :action: check the macro value of RBA_WDGALV_TEST in rba_WdgAlv_Cfg.h
            :expected_result: If the macro value is 0, rba_WdgAlv_Test code part is disabled in rba_WdgAlv_Cfg.c.If the macro value is 1, rba_WdgAlv_Test code part is enabled in rba_WdgAlv_Cfg.c
            :post_condition: none
