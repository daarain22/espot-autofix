***************************************
Test Cases: rba_wdgsconfadapt_swqt_spec
***************************************

##################
List of Test Cases
##################

.. needtable:: Overview of Test Cases
   :types: test_case
   :filter: docname == "rba_WdgSConfAdapt/docs/src/test/testcase/rba_wdgsconfadapt_swqt_spec"
   :style: table
   :columns: id, title, verified_artifact
   :sort: title


#############
Detailed View
#############

.. test_case:: Validation of the configuration  for rba_WdgSConfAdapt
   :id: TC_f8329deb5a05
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_dd0841b713e9, SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_1bd8ea4f15fa, SWREQ_fe046d592631, SWREQ_1d9d50a5444e
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the required tags for encapsulated modules (Wdg, WdgIf, WdgM, rba_WdgAlv, rba_WdgDeadline)
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgsconfadapt_config_validation_test.pkg
   :comments: none

   Description
   ===========
   Validation of the configuration  for rba_WdgSConfAdapt

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgSConfAdapt
         * Requirement ID (Link to DOORS) : PS-681a0_3628 PS-681a0_3979 PS-681a0_3981 PS-681a0_3993 PS-681a0_3967 PS-681a0_3900
         * expected_result : Check there is no validation error for the configuration.  If there is a configuration mismatch then rba_WdgSConfAdapt should report corrrespondig validation error.
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC01

   .. test_step:: Validation of the configuration  for rba_WdgSConfAdapt
      :id: TSTEP_546b32fc9b95
      :pre_condition: Configure the required tags for encapsulated modules (Wdg, WdgIf, WdgM, rba_WdgAlv, rba_WdgDeadline)
      :action: Perform partial build for the processor action: 'rba_WdgSConfAdapt_Validate' on Build Control view
      :expected_result: Check there is no validation error for the configuration.  If there is a configuration mismatch then rba_WdgSConfAdapt should report corrrespondig validation error.
      :post_condition: none


.. test_case:: Validation for the DET configuration
   :id: TC_6d9f6a22555a
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_dd0841b713e9
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the tag "Development error detection" as "True" or "False"
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgsconfadapt_DET_validation_test.pkg
   :comments: none

   Description
   ===========
   Validation for the DET configuration

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgSConfAdapt
         * Requirement ID (Link to DOORS) : PS-681a0_3672 PS-681a0_3673 PS-681a0_3674 PS-681a0_3675 PS-681a0_3628
         * expected_result : Check the generated macros should be set to "STD_ON" ,if DET is enabled. Check the generated macros should be set to "STD_OFF", if DET is disabled.
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC02

   .. test_step:: Validation for the DET configuration
      :id: TSTEP_a0418923c321
      :pre_condition: Configure the tag "Development error detection" as "True" or "False"
      :action: Perform partial build for the processor action: 'rba_WdgSConfAdapt_Validate' on Build Control view
      :expected_result: Check the generated macros should be set to "STD_ON" ,if DET is enabled. Check the generated macros should be set to "STD_OFF", if DET is disabled.
      :post_condition: none


.. test_case:: Forwarding of configurations to Watchdog driver
   :id: TC_471371d57b94
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_1bd8ea4f15fa, SWREQ_21a02fe8389b, SWREQ_dd0841b713e9
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the required tags for watchdog driver
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgsconfadapt_config_wdg_driver_test.pkg
   :comments: none

   Description
   ===========
   Forwarding of configurations to Watchdog driver

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgSConfAdapt
         * Requirement ID (Link to DOORS) : PS-681a0_3683 PS-681a0_3684 PS-681a0_3685 PS-681a0_3686 PS-681a0_3900 PS-681a0_3689 PS-681a0_3993 PS-681a0_3719 PS-681a0_3628
         * expected_result : Verify the forwarded configuration values to Watchdog driver
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC03

   .. test_step:: Forwarding of configurations to Watchdog driver
      :id: TSTEP_9489504a1fd8
      :pre_condition: Configure the required tags for watchdog driver
      :action: Execute the forward action 'rba_WdgSConfAdapt_Wdg_Forward' available under 'Build Control View'
      :expected_result: Verify the forwarded configuration values to Watchdog driver
      :post_condition: none


.. test_case:: Forwarding of configurations to WdgM
   :id: TC_bb0bfaac56ac
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_3ed7874323b5, SWREQ_b802867ac4e0, SWREQ_96afb8b82d17, SWREQ_135070e12caf, SWREQ_231c0d60cb18, SWREQ_86a92de84d98, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_1bd8ea4f15fa, SWREQ_f5b953e40439, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_f39f9a46fb6e, SWREQ_1b3482825aaa, SWREQ_84ea063c507c, SWREQ_21a02fe8389b, SWREQ_d92b10dd2cb8, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd, SWREQ_dd0841b713e9
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the required tags for WdgM
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgsconfadapt_config_wdgm_test.pkg
   :comments: none

   Description
   ===========
   Forwarding of configurations to WdgM

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgSConfAdapt
         * Requirement ID (Link to DOORS) : PS-681a0_3870 PS-681a0_3696 PS-681a0_3697 PS-681a0_3698 PS-681a0_3699 PS-681a0_3872 PS-681a0_3700 PS-681a0_3701 PS-681a0_3702 PS-681a0_3703 PS-681a0_3704 PS-681a0_3873 PS-681a0_3993 PS-681a0_3963 PS-681a0_3965 PS-681a0_3964 PS-681a0_3962 PS-681a0_3996 PS-681a0_3687 PS-681a0_3719 PS-681a0_3720 PS-681a0_3722 PS-681a0_3854 PS-681a0_3968 PS-681a0_3628
         * expected_result : Verify the forwarded configuration values to WdgM
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC04

   .. test_step:: Forwarding of configurations to WdgM
      :id: TSTEP_fab5640fd5b6
      :pre_condition: Configure the required tags for WdgM
      :action: Execute the forward action 'rba_WdgSConfAdapt_WdgM_Forward' available under 'Build Control View'
      :expected_result: Verify the forwarded configuration values to WdgM
      :post_condition: none


.. test_case:: Forwarding of configurations to WdgIf
   :id: TC_b495f4f9b362
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_1bd8ea4f15fa, SWREQ_84ea063c507c, SWREQ_dd0841b713e9
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the required tags for WdgIf
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgsconfadapt_config_wdgif_test.pkg
   :comments: none

   Description
   ===========
   Forwarding of configurations to WdgIf

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgSConfAdapt
         * Requirement ID (Link to DOORS) : PS-681a0_3993 PS-681a0_3687 PS-681a0_3628
         * expected_result : Verify the forwarded configuration values to WdgIf
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC05

   .. test_step:: Forwarding of configurations to WdgIf
      :id: TSTEP_99d7ca15d26c
      :pre_condition: Configure the required tags for WdgIf
      :action: Execute the forward action 'rba_WdgSConfAdapt_WdgIf_Forward' available under 'Build Control View'
      :expected_result: Verify the forwarded configuration values to WdgIf
      :post_condition: none


.. test_case:: Forwarding of configurations to rba_WdgAlv
   :id: TC_e33f1b7a476a
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_1bd8ea4f15fa, SWREQ_9e1cd3705238, SWREQ_dd0841b713e9
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the required tags for rba_WdgAlv
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgsconfadapt_config_wdgalv_test.pkg
   :comments: none

   Description
   ===========
   Forwarding of configurations to rba_WdgAlv

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgSConfAdapt
         * Requirement ID (Link to DOORS) : PS-681a0_3993 PS-681a0_3727 PS-681a0_3628
         * expected_result : Verify the forwarded configuration values to rba_WdgAlv
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC06

   .. test_step:: Forwarding of configurations to rba_WdgAlv
      :id: TSTEP_27a79bd3af8c
      :pre_condition: Configure the required tags for rba_WdgAlv
      :action: Execute the forward action 'rba_WdgSConfAdapt_rba_WdgAlv_Forward' available under 'Build Control View'
      :expected_result: Verify the forwarded configuration values to rba_WdgAlv
      :post_condition: none


.. test_case:: Forwarding of configurations to rba_WdgDeadline
   :id: TC_2f5f8d9714c8
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_1bd8ea4f15fa, SWREQ_9e1cd3705238, SWREQ_dd0841b713e9
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Configure the required tags for rba_WdgDeadline
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rba_wdgsconfadapt_config_wdgdeadline_test.pkg
   :comments: none

   Description
   ===========
   Forwarding of configurations to rba_WdgDeadline

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rba_WdgSConfAdapt
         * Requirement ID (Link to DOORS) : PS-681a0_3993 PS-681a0_3727 PS-681a0_3628
         * expected_result : Verify the forwarded configuration values to rba_WdgDeadline
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC07

   .. test_step:: Forwarding of configurations to rba_WdgDeadline
      :id: TSTEP_f3482d946a97
      :pre_condition: Configure the required tags for rba_WdgDeadline
      :action: Execute the forward action 'rba_WdgSConfAdapt_rba_WdgDeadline_Forward' available under 'Build Control View'
      :expected_result: Verify the forwarded configuration values to rba_WdgDeadline
      :post_condition: none
