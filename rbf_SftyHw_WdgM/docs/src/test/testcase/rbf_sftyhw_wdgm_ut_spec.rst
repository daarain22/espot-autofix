***********************************
Test Cases: rbf_sftyhw_wdgm_ut_spec
***********************************

##################
List of Test Cases
##################

.. needtable:: Overview of Test Cases
   :types: test_case
   :filter: docname == "rbf_SftyHw_WdgM/docs/src/test/testcase/rbf_sftyhw_wdgm_ut_spec"
   :style: table
   :columns: id, title, verified_artifact
   :sort: title


#############
Detailed View
#############

.. test_case:: Validation of the System Constant
   :id: TC_c2c82dbb0313
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Enable the WDGSAPL_SFTYHW_SC
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_sc_test
   :comments: Test case is to check the FC details available in BC:WdgSApl.

   Description
   ===========
   Validation of the System Constant

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD, Rte_Runnable_X_Y_Return_dSD.
         * expected_result : 1.FC\-ARB : rbf_SftyHw_WdgM can be listed in BC:WdgSApl.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC01

   .. test_step:: Validation of the System Constant
      :id: TSTEP_b19e1dae6e17
      :pre_condition: Enable the WDGSAPL_SFTYHW_SC
      :action: Check the FC details in SDOM
      :expected_result: 1.FC-ARB : rbf_SftyHw_WdgM can be listed in BC:WdgSApl.
      :post_condition: none


.. test_case:: Validation of the System Constant
   :id: TC_e93e5ff1b843
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Disable the WDGSAPL_SFTYHW_SC
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_sc_test
   :comments: Test case is to check the FC details available in BC:WdgSApl.

   Description
   ===========
   Validation of the System Constant

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) :
         * expected_result : 1.FC\-ARB : rba_WdgAlv, FC\-ARB : rba_WdgDeadline and FC\-ARB : rba_WdgSConfAdapt can be listed in BC:WdgSApl.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC02

   .. test_step:: Validation of the System Constant
      :id: TSTEP_7eaa2fec7d24
      :pre_condition: Disable the WDGSAPL_SFTYHW_SC
      :action: Check the FC details in SDOM
      :expected_result: 1.FC-ARB : rba_WdgAlv, FC-ARB : rba_WdgDeadline and FC-ARB : rba_WdgSConfAdapt can be listed in BC:WdgSApl.
      :post_condition: none


.. test_case:: Validation of the configuration  for rbf_SftyHw_WdgM
   :id: TC_fdf2e97d7ea5
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the required tags for encapsulated modules (WdgIf, WdgM)
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_config_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of the configuration  for rbf_SftyHw_WdgM

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD, Rte_Runnable_X_Y_Return_dSD.
         * expected_result : 1.Check there is no validation error for the configuration.  2.If there is a configuration mismatch then WdgM should report corrrespondig validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC03

   .. test_step:: Validation of the configuration  for rbf_SftyHw_WdgM
      :id: TSTEP_5b5a5436f6fc
      :pre_condition: Configure the required tags for encapsulated modules (WdgIf, WdgM)
      :action: Perform partial build for the processor action: 'WdgM_Validate' and 'WdgIf_Validate' on Build Control view
      :expected_result: 1.Check there is no validation error for the configuration.  2.If there is a configuration mismatch then WdgM should report corrrespondig validation error.
      :post_condition: none


.. test_case:: Configure the cyclic runnable in Alive Supervision
   :id: TC_7fcb0ff1c81b
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure one cyclic runnable in Alive supervision and no cyclic runnables are configured in deadline supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_cyc_alv_test
   :comments: Testcase is to check the Cyclic Runnable configuration

   Description
   ===========
   Configure the cyclic runnable in Alive Supervision

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD
         * expected_result : 1.Cyclic Runnable should only be visible under Alive Supervision and the deadline supervision should be empty in Ecuc Navigator.                                                                                                                                                                                  2.Cyclic Runnable name is stored in Alive Runnable list and this information can be seen in console.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC04

   .. test_step:: Configure the cyclic runnable in Alive Supervision
      :id: TSTEP_32fa9b30e3f6
      :pre_condition: Configure one cyclic runnable in Alive supervision and no cyclic runnables are configured in deadline supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Generate' on Build Control view
      :expected_result: 1.Cyclic Runnable should only be visible under Alive Supervision and the deadline supervision should be empty in Ecuc Navigator.                                                                                                                                                                                  2.Cyclic Runnable name is stored in Alive Runnable list and this information can be seen in console.
      :post_condition: none


.. test_case:: Configure the cyclic runnable in Deadline Supervision
   :id: TC_1163fb04e55c
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure one cyclic runnable in Deadline supervision and no cyclic runnables are configured in alive supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_cyc_deadline_test
   :comments: Testcase is to check the Cyclic Runnable configuration

   Description
   ===========
   Configure the cyclic runnable in Deadline Supervision

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD, Rte_Runnable_X_Y_Return_dSD.
         * expected_result : 1.Cyclic Runnable should only be visible under Deadline Supervision and the alive supervision should be empty in Ecuc Navigator.                                                                                                                                                                               2.Cyclic Runnable names is stored in Deadline Runnable list and this information can be seen in console.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC05

   .. test_step:: Configure the cyclic runnable in Deadline Supervision
      :id: TSTEP_51b3316bb45d
      :pre_condition: Configure one cyclic runnable in Deadline supervision and no cyclic runnables are configured in alive supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Generate' on Build Control view
      :expected_result: 1.Cyclic Runnable should only be visible under Deadline Supervision and the alive supervision should be empty in Ecuc Navigator.                                                                                                                                                                               2.Cyclic Runnable names is stored in Deadline Runnable list and this information can be seen in console.
      :post_condition: none


.. test_case:: Configure the cyclic runnable in Alive and Deadline Supervision
   :id: TC_8b70aa704aa7
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure one cyclic runnable in Alive supervision and one cyclic runnable in deadline supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_cyc_alv_deadline_test
   :comments: Testcase is to check the Cyclic Runnable configuration

   Description
   ===========
   Configure the cyclic runnable in Alive and Deadline Supervision

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD, Rte_Runnable_X_Y_Return_dSD.
         * expected_result : 1.Cyclic Runnables should be visible under both alive and deadline supervision in Ecuc Navigator.                                                                                2.Check whether the cyclic runnable is configured for alive supervision is present in the runnable is configured for deadline supervision.If the same name is present in both supervisions, consider it as one cyclic runnable and If the both supervisions have configured the different cyclic runnable, consider it as two cyclic runnables.Display the runnables names from the 'Runnable_List' in the console.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC06

   .. test_step:: Configure the cyclic runnable in Alive and Deadline Supervision
      :id: TSTEP_1d5e95be9865
      :pre_condition: Configure one cyclic runnable in Alive supervision and one cyclic runnable in deadline supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Generate' on Build Control view
      :expected_result: 1.Cyclic Runnables should be visible under both alive and deadline supervision in Ecuc Navigator.                                                                                2.Check whether the cyclic runnable is configured for alive supervision is present in the runnable is configured for deadline supervision.If the same name is present in both supervisions, consider it as one cyclic runnable and If the both supervisions have configured the different cyclic runnable, consider it as two cyclic runnables.Display the runnables names from the 'Runnable_List' in the console.
      :post_condition: none


.. test_case:: No Cyclic Runnable configuration in Alive and Deadline Supervision
   :id: TC_bbddefd54449
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Runnable is not configured in Alive and Deadline supervision
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_cyc_alv_deadline_test
   :comments: Testcase is to check the Cyclic Runnable configuration

   Description
   ===========
   No Cyclic Runnable configuration in Alive and Deadline Supervision

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) :
         * expected_result : Alive and Deadline supervision should be empty in Ecuc Navigator."Cyclic Runnable is not configured hence no code is generated for Monitoring" this statement can be seen in the console.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC07

   .. test_step:: No Cyclic Runnable configuration in Alive and Deadline Supervision
      :id: TSTEP_af6a8a0421c8
      :pre_condition: Runnable is not configured in Alive and Deadline supervision
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Generate' on Build Control view
      :expected_result: Alive and Deadline supervision should be empty in Ecuc Navigator."Cyclic Runnable is not configured hence no code is generated for Monitoring" this statement can be seen in the console.
      :post_condition: none


.. test_case:: Validation of the Supervised Entity Name Length
   :id: TC_51f758496911
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the supervised entity name(WdgMSupervisedEntity).
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_entry_length_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of the Supervised Entity Name Length

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD,Rte_Runnable_X_Y_Return_dSD.
         * expected_result : 1.Verify that the supervised entity name length is configured to be 45 characters. 2.If there is a mismatch in the length, then rbf_SftyHw_WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC08

   .. test_step:: Validation of the Supervised Entity Name Length
      :id: TSTEP_caab8a986523
      :pre_condition: Configure the supervised entity name(WdgMSupervisedEntity).
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Validate' on Build Control view
      :expected_result: 1.Verify that the supervised entity name length is configured to be 45 characters. 2.If there is a mismatch in the length, then rbf_SftyHw_WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of the Supervised Entity Checkpoint Name Length
   :id: TC_da67855e2e80
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the supervised entity checkpoint name(WdgMCheckpoint).
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_entry_checkpoint_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of the Supervised Entity Checkpoint Name Length

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD,Rte_Runnable_X_Y_Return_dSD.
         * expected_result : 1.Verify that the supervised entity checkpoint name length is configured to be 55 characters. 2.If there is a mismatch in the length, then rbf_SftyHw_WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC09

   .. test_step:: Validation of the Supervised Entity Checkpoint Name Length
      :id: TSTEP_15fad337777c
      :pre_condition: Configure the supervised entity checkpoint name(WdgMCheckpoint).
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Validate' on Build Control view
      :expected_result: 1.Verify that the supervised entity checkpoint name length is configured to be 55 characters. 2.If there is a mismatch in the length, then rbf_SftyHw_WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of the WdgMAliveSupervisionCheckpointRef
   :id: TC_086a95388ce2
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the supervisied entity checkpoint name(WdgMCheckpoint) and refer the same name as the Ecuc reference value to the Alive supervision.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_alv_checkpoint_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of the WdgMAliveSupervisionCheckpointRef

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD
         * expected_result : 1.Verify that the WdgMAliveSupervisionCheckpointRef is referring to supervised entity checkpoint name that ends with "Chkpnt_Strt". Note that only "ChkPnt_Strt" is supported in Alive supervision. 2.If there is any mismatch in the configuration, then rbf_SftyHw_WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC10

   .. test_step:: Validation of the WdgMAliveSupervisionCheckpointRef
      :id: TSTEP_ba8185acf169
      :pre_condition: Configure the supervisied entity checkpoint name(WdgMCheckpoint) and refer the same name as the Ecuc reference value to the Alive supervision.
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Validate' on Build Control view
      :expected_result: 1.Verify that the WdgMAliveSupervisionCheckpointRef is referring to supervised entity checkpoint name that ends with "Chkpnt_Strt". Note that only "ChkPnt_Strt" is supported in Alive supervision. 2.If there is any mismatch in the configuration, then rbf_SftyHw_WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of the WdgMDeadlineStartRef
   :id: TC_988260db4c22
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the supervised entity checkpoint name(WdgMCheckpoint) and refer the same name as the Ecuc reference value to the Deadline supervision.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_deadline_start_ref_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of the WdgMDeadlineStartRef

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD
         * expected_result : 1.Verify that the WdgMDeadlineStartRef is referring to supervised entity checkpoint name that ends with "Chkpnt_Strt".  2.If there is any mismatch in the configuration, the rbf_SftyHw_WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC11

   .. test_step:: Validation of the WdgMDeadlineStartRef
      :id: TSTEP_56c0de4bd08f
      :pre_condition: Configure the supervised entity checkpoint name(WdgMCheckpoint) and refer the same name as the Ecuc reference value to the Deadline supervision.
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Validate' on Build Control view
      :expected_result: 1.Verify that the WdgMDeadlineStartRef is referring to supervised entity checkpoint name that ends with "Chkpnt_Strt".  2.If there is any mismatch in the configuration, the rbf_SftyHw_WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of the WdgMDeadlineStopRef
   :id: TC_c0c0dca3770a
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the supervised entity checkpoint name(WdgMCheckpoint) and refer the same name as the Ecuc reference value to the Deadline supervision.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_deadline_stop_ref_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of the WdgMDeadlineStopRef

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Return_dSD
         * expected_result : 1.Verify that the WdgMDeadlineStopRef is referring to supervised entity checkpoint name that ends with "Chkpnt_End". 2.If there is any mismatch in the configuration, the rbf_SftyHw_WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC12

   .. test_step:: Validation of the WdgMDeadlineStopRef
      :id: TSTEP_145a5301d283
      :pre_condition: Configure the supervised entity checkpoint name(WdgMCheckpoint) and refer the same name as the Ecuc reference value to the Deadline supervision.
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Validate' on Build Control view
      :expected_result: 1.Verify that the WdgMDeadlineStopRef is referring to supervised entity checkpoint name that ends with "Chkpnt_End". 2.If there is any mismatch in the configuration, the rbf_SftyHw_WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of internal transition container
   :id: TC_57fda1819e7f
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_38abef7cb30f
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the internal transition container in the Supervised Entity.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_int_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of internal transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : A_Start_dSD,B_Start_dSD
         * expected_result : 1.Verify that the initial and final checkpoints are configured in the supervised entity. If the initial and final checkpoints are not not configured then WdgM should report the corresponding error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC13

   .. test_step:: Validation of internal transition container
      :id: TSTEP_855826328431
      :pre_condition: Configure the internal transition container in the Supervised Entity.
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.Verify that the initial and final checkpoints are configured in the supervised entity. If the initial and final checkpoints are not not configured then WdgM should report the corresponding error.
      :post_condition: none


.. test_case:: Validation of internal transition container
   :id: TC_a43c0664c584
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_38abef7cb30f
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the initial and final checkpoints in the Supervised entity.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_int_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of internal transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : A_Start_dSD,B_Start_dSD
         * expected_result : 1.Verify that the internal transition is configured in the supervised entity.If the internal transition is not configured then WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC14

   .. test_step:: Validation of internal transition container
      :id: TSTEP_e301945faba7
      :pre_condition: Configure the initial and final checkpoints in the Supervised entity.
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.Verify that the internal transition is configured in the supervised entity.If the internal transition is not configured then WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of internal transition container
   :id: TC_97303cbe5cf6
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_38abef7cb30f
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the initial and final checkpoints in the Supervised entity.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_int_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of internal transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : A_Start_dSD,B_Start_dSD
         * expected_result : 1.For internal graph creation, it is essential to verify that the initial and final checkpoints belong to the same supervised entity \(SE\).  If the initial and final checkpoints does not belong to the same SE, WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC15

   .. test_step:: Validation of internal transition container
      :id: TSTEP_857840b2cddb
      :pre_condition: Configure the initial and final checkpoints in the Supervised entity.
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.For internal graph creation, it is essential to verify that the initial and final checkpoints belong to the same supervised entity (SE).  If the initial and final checkpoints does not belong to the same SE, WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of internal transition container
   :id: TC_69ff000dac73
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_38abef7cb30f
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the initial and final checkpoints in the Supervised entity and internal transition also configured in the supervised entity.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_int_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of internal transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : A_Start_dSD,B_Start_dSD
         * expected_result : 1.Verify that initial checkpoint is configured as Source checkpoint and final checkpoint is configured as destination checkpoint. If the source and destination checkpoint are configured incorrectly then WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC16

   .. test_step:: Validation of internal transition container
      :id: TSTEP_5e12ef0e8f5a
      :pre_condition: Configure the initial and final checkpoints in the Supervised entity and internal transition also configured in the supervised entity.
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.Verify that initial checkpoint is configured as Source checkpoint and final checkpoint is configured as destination checkpoint. If the source and destination checkpoint are configured incorrectly then WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of external transition container
   :id: TC_2369630ad9fd
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_125d0c3c548d
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the initial and final checkpoint in the mode and external transition container also configured in the mode.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_ext_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of external transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : C_Start_dSD,D_Start_dSD
         * expected_result : 1.Verify that the source checkpoint and destination checkpoint are configured in external supervision should be appear only  once in the same mode. If there is any repetition of these checkpoints, then WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC17

   .. test_step:: Validation of external transition container
      :id: TSTEP_b471ca6147b2
      :pre_condition: Configure the initial and final checkpoint in the mode and external transition container also configured in the mode.
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.Verify that the source checkpoint and destination checkpoint are configured in external supervision should be appear only  once in the same mode. If there is any repetition of these checkpoints, then WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of external transition container
   :id: TC_6b21a0ffb10f
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_125d0c3c548d
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the initial and final checkpoint in the mode and external transition container also configured in the mode.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_ext_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of external transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : C_Start_dSD,D_Start_dSD
         * expected_result : 1.Verify that the initial checkpoint should be configured as source checkpoint and final checkpoint should be configured as destination checkpoint. If initial checkpoint is configured as destination checkpoint and final checkpoint is configured as source checkpoint, then WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC18

   .. test_step:: Validation of external transition container
      :id: TSTEP_61e1e4b1f3af
      :pre_condition: Configure the initial and final checkpoint in the mode and external transition container also configured in the mode.
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.Verify that the initial checkpoint should be configured as source checkpoint and final checkpoint should be configured as destination checkpoint. If initial checkpoint is configured as destination checkpoint and final checkpoint is configured as source checkpoint, then WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of external transition container
   :id: TC_3ea166d1fea9
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_125d0c3c548d
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the more than one initial and final checkpoint in the mode and external transition container also configured in the mode.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_ext_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of external transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : C_Start_dSD,D_Start_dSD
         * expected_result : 1.Verify that different checkpoint is configured in initial checkpoint.If  same checkpoint is configured more than once as WdgMExternalCheckpointInitialRef in external graph,then WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC19

   .. test_step:: Validation of external transition container
      :id: TSTEP_447ba5678708
      :pre_condition: Configure the more than one initial and final checkpoint in the mode and external transition container also configured in the mode.
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.Verify that different checkpoint is configured in initial checkpoint.If  same checkpoint is configured more than once as WdgMExternalCheckpointInitialRef in external graph,then WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of external transition container
   :id: TC_65d73b20c6e1
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_125d0c3c548d
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the more than one initial and final checkpoint in the mode and external transition container also configured in the mode.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_ext_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of external transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : C_Start_dSD,D_Start_dSD
         * expected_result : 1.Verify that different checkpoint is configured in final checkpoint.If  same checkpoint is configured more than once as WdgMExternalCheckpointFinalRef in external graph,then WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC20

   .. test_step:: Validation of external transition container
      :id: TSTEP_ee6dbb17602c
      :pre_condition: Configure the more than one initial and final checkpoint in the mode and external transition container also configured in the mode.
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.Verify that different checkpoint is configured in final checkpoint.If  same checkpoint is configured more than once as WdgMExternalCheckpointFinalRef in external graph,then WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of external transition container
   :id: TC_0190688990ef
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_125d0c3c548d
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure the initial and final checkpoint in the mode and external transition container also configured in the mode.
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_ext_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of external transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : C_Start_dSD,D_Start_dSD
         * expected_result : 1.Check that atleast two different supervision entity checkpoints configured in external graph.If not, wdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC21

   .. test_step:: Validation of external transition container
      :id: TSTEP_a9207e53347b
      :pre_condition: Configure the initial and final checkpoint in the mode and external transition container also configured in the mode.
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.Check that atleast two different supervision entity checkpoints configured in external graph.If not, wdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of external and internal transition container
   :id: TC_f162e7842496
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_125d0c3c548d, DESIGN_38abef7cb30f
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Same checkpoints is configured as source checkpoint in both internal and external graph
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_int_ext_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of external and internal transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : C_Start_dSD,D_Start_dSD,A_Start_dSD,B_Start_dSD
         * expected_result : 1.To check whether the same checkpoint is configured as source checkpoint in both Internal and External Graph. If Yes,WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC22

   .. test_step:: Validation of external and internal transition container
      :id: TSTEP_e8f8bf4ab985
      :pre_condition: Same checkpoints is configured as source checkpoint in both internal and external graph
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.To check whether the same checkpoint is configured as source checkpoint in both Internal and External Graph. If Yes,WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Validation of external and internal transition container
   :id: TC_d996641b1b38
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_125d0c3c548d, DESIGN_38abef7cb30f
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Same checkpoints is configured as destination checkpoint in both internal and external graph
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_int_ext_trans_test
   :comments: Test case is to check the validation of the configuration.

   Description
   ===========
   Validation of external and internal transition container

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : C_Start_dSD,D_Start_dSD,A_Start_dSD,B_Start_dSD
         * expected_result : 1.To check whether the same checkpoint is configured as destination checkpoint in both Internal and External Graph. If Yes,WdgM should report the corresponding validation error.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC23

   .. test_step:: Validation of external and internal transition container
      :id: TSTEP_29c0d8bc67bf
      :pre_condition: Same checkpoints is configured as destination checkpoint in both internal and external graph
      :action: Perform partial build for the 'WdgM_Validate' action on Build Control view
      :expected_result: 1.To check whether the same checkpoint is configured as destination checkpoint in both Internal and External Graph. If Yes,WdgM should report the corresponding validation error.
      :post_condition: none


.. test_case:: Configure the ini runnable in Alive Supervision
   :id: TC_fdc55c30df22
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure one ini runnable in Alive supervision and no ini runnables are configured in deadline supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_ini_alv_test
   :comments: Testcase is to check the Ini Runnable configuration

   Description
   ===========
   Configure the ini runnable in Alive Supervision

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD
         * expected_result : 1.Ini Runnable should only be visible under Alive Supervision and the deadline supervision should be empty in Ecuc Navigator.                                                                                                                                                                                               2.Ini Runnable name is stored in "Alive_Ini_Runnable_List" and this information can be seen in console.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC24

   .. test_step:: Configure the ini runnable in Alive Supervision
      :id: TSTEP_4ca72f8194c7
      :pre_condition: Configure one ini runnable in Alive supervision and no ini runnables are configured in deadline supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Generate' on Build Control view
      :expected_result: 1.Ini Runnable should only be visible under Alive Supervision and the deadline supervision should be empty in Ecuc Navigator.                                                                                                                                                                                               2.Ini Runnable name is stored in "Alive_Ini_Runnable_List" and this information can be seen in console.
      :post_condition: none


.. test_case:: Configure the ini runnable in Deadline Supervision
   :id: TC_7016d32519f6
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure one ini runnable in Deadline supervision and no eini runnables are configured in alive supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_ini_deadline_test
   :comments: Testcase is to check the Ini Runnable configuration

   Description
   ===========
   Configure the ini runnable in Deadline Supervision

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD, Rte_Runnable_X_Y_Return_dSD.
         * expected_result : 1.Ini Runnable should only be visible under Deadline Supervision and the alive supervision should be empty in Ecuc Navigator.                                                                                                                                                                                  2.Ini Runnable names is stored in "Deadline_Ini_Runnable_List" and this information can be seen in console.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC25

   .. test_step:: Configure the ini runnable in Deadline Supervision
      :id: TSTEP_a32aa2670823
      :pre_condition: Configure one ini runnable in Deadline supervision and no eini runnables are configured in alive supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Generate' on Build Control view
      :expected_result: 1.Ini Runnable should only be visible under Deadline Supervision and the alive supervision should be empty in Ecuc Navigator.                                                                                                                                                                                  2.Ini Runnable names is stored in "Deadline_Ini_Runnable_List" and this information can be seen in console.
      :post_condition: none


.. test_case:: Configure the ini runnable in Alive and Deadline Supervision
   :id: TC_f6937db1720c
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Configure one ini runnable in Alive supervision and one ini runnable in deadline supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_ini_alv_deadline_test
   :comments: Testcase is to check the Ini Runnable configuration

   Description
   ===========
   Configure the ini runnable in Alive and Deadline Supervision

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : Rte_Runnable_X_Y_Start_dSD, Rte_Runnable_X_Y_Return_dSD.
         * expected_result : 1.Ini Runnables should be visible under both alive and deadline supervision in Ecuc Navigator.                                                                                       Check whether the ini runnable is configured for alive supervision is present in the ini runnable is configured for deadline supervision.If the same name is present in both supervisions, consider it as one ini runnable and If the both supervisions have configured the different ini runnable, consider it as two runnables.Display the ini runnables names from the 'Runnable_Ini_List' in the console.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC26

   .. test_step:: Configure the ini runnable in Alive and Deadline Supervision
      :id: TSTEP_4a25120cb062
      :pre_condition: Configure one ini runnable in Alive supervision and one ini runnable in deadline supervision in rbf_SftyHw_WdgM_ecuvalues.arxml
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Generate' on Build Control view
      :expected_result: 1.Ini Runnables should be visible under both alive and deadline supervision in Ecuc Navigator.                                                                                       Check whether the ini runnable is configured for alive supervision is present in the ini runnable is configured for deadline supervision.If the same name is present in both supervisions, consider it as one ini runnable and If the both supervisions have configured the different ini runnable, consider it as two runnables.Display the ini runnables names from the 'Runnable_Ini_List' in the console.
      :post_condition: none


.. test_case:: No ini Runnable configuration in Alive and Deadline Supervision
   :id: TC_b3cb0bb36010
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_0a4a4dff1b43, DESIGN_6811d89ef596
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: Ini Runnable is not configured in Alive and Deadline supervision
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_SftyHw_WdgM_no_ini_alv_deadline_test
   :comments: Testcase is to check the Ini Runnable configuration

   Description
   ===========
   No ini Runnable configuration in Alive and Deadline Supervision

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) :
         * expected_result : Alive and Deadline supervision should be empty in Ecuc Navigator."Ini Runnable is not configured hence no code is generated for Monitoring" this statement can be seen in the console.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC27

   .. test_step:: No ini Runnable configuration in Alive and Deadline Supervision
      :id: TSTEP_aa82eb9ef32b
      :pre_condition: Ini Runnable is not configured in Alive and Deadline supervision
      :action: Perform partial build for the processor action: 'rbf_SftyHw_WdgM_Generate' on Build Control view
      :expected_result: Alive and Deadline supervision should be empty in Ecuc Navigator."Ini Runnable is not configured hence no code is generated for Monitoring" this statement can be seen in the console.
      :post_condition: none


.. test_case:: Verify the event scheduling
   :id: TC_e347e2ffab28
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_7498199a4dd8, DESIGN_23a42e7a0084
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: rbf_SftyHw_WdgM_Mainfunction is created as event
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: Test_rbf_SftyHw_WdgM_Mainfunction
   :comments: Test case is to check the validation of the Event scheduling.

   Description
   ===========
   Verify the event scheduling

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : rbf_SftyHw_WdgM_Mainfunction_dSD
         * expected_result : 1.Verify whether the rbf_SftyHw_WdgM_Mainfunction function is scheduled in 10ms raster.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC28

   .. test_step:: Verify the event scheduling
      :id: TSTEP_50dbae0c2c84
      :pre_condition: rbf_SftyHw_WdgM_Mainfunction is created as event
      :action: Trigger the BCT and MDGB build
      :expected_result: 1.Verify whether the rbf_SftyHw_WdgM_Mainfunction function is scheduled in 10ms raster.
      :post_condition: none

.. test_case:: Verify Ini End implementation
   :id: TC_ba2e337734fb
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: DESIGN_23a42e7a0084
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Unit Verification
   :pre_condition: rbf_SftyHw_WdgM_IniEnd is created as process.Mode should be in Initial
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: Test_rbf_SftyHw_WdgM_IniEnd
   :comments: Updated Test case is to check the validation of the Mode Change.

   Description
   ===========
   Verify Ini End implementation

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Design Identifier (Link to Design-Doc) : rbf_SftyHw_WdgM_IniEnd
         * expected_result : 1.Verify whether the rbf_SftyHw_WdgM_IniEnd function is scheduled in IniEnd task and Mode Switch is happening.
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC29

   .. test_step:: Verify Ini End implementation
      :id: TSTEP_783233c9af5a
      :pre_condition: rbf_SftyHw_WdgM_IniEnd is created as process.Mode should be in Initial
      :action: Trigger the BCT and MDGB build
      :expected_result: 1.Verify whether the rbf_SftyHw_WdgM_IniEnd function is scheduled in IniEnd task and Mode Switch is happening.
      :post_condition: none
