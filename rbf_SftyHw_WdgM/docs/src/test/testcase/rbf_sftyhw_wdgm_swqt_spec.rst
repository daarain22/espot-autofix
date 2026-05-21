*************************************
Test Cases: rbf_sftyhw_wdgm_swqt_spec
*************************************

##################
List of Test Cases
##################

.. needtable:: Overview of Test Cases
   :types: test_case
   :filter: docname == "rbf_SftyHw_WdgM/docs/src/test/testcase/rbf_sftyhw_wdgm_swqt_spec"
   :style: table
   :columns: id, title, verified_artifact
   :sort: title


#############
Detailed View
#############

.. test_case:: Deadline and Alive monitoring of Runnable
   :id: TC_f4f397f8c862
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_82cf0b7c0576, SWREQ_3137970cae44, SWREQ_6b6eb8acf5b4, SWREQ_9b1568a94429
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Decision Table Testing
   :test_environment: HiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_sfthw_wdgm_alv_monitoring.pkg
   :comments: none

   Description
   ===========
   Deadline and Alive monitoring of Runnable

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Requirement ID (Link to DOORS) : PS-307740_288 PS-307740_272 PS-307740_201 PS-307740_237
         * expected_result : Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  Rte_Runnable_X_Y_Start\(\) is hit                                                                                                        Where X indicates Software Component type and                                                                                      Y indicates Runnable Entity Name.
         * to be retested on impact : HIL
         * Test Case Status (optional) : Test case is to check the Deadline and Alive monitoring functionality of a Runnbale using the generated API
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC01

   .. test_step:: Deadline and Alive monitoring of Runnable
      :id: TSTEP_ac5a986a34d3
      :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
      :action: 1. Set a SW breakpoint at the function definition "Rte_Runnable_X_Y_Start" (in corresponding Core) 2. Set a SW breakpoint at the function call "WdgM_CheckpointReached" inside Rte_Runnable_X_Y_Start (in corresponding Core) 3. Reset and run the SW till it hits the breakpoint at Rte_Runnable_X_Y_Start()                                                                                                  Where X indicates Software Component type and Y indicates Runnable Entity Name.
      :expected_result: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  Rte_Runnable_X_Y_Start() is hit                                                                                                        Where X indicates Software Component type and                                                                                      Y indicates Runnable Entity Name.
      :post_condition: none


.. test_case:: Deadline monitoring of Runnable
   :id: TC_f3888153ba3b
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_dc333fe4997f, SWREQ_0c8e122f55f2, SWREQ_5425993f2873, SWREQ_a2dc22185673
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Decision Table Testing
   :test_environment: HiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_sfthw_wdgm_deadline_monitoring.pkg
   :comments: none

   Description
   ===========
   Deadline monitoring of Runnable

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Requirement ID (Link to DOORS) : PS-307740_289 PS-307740_273 PS-307740_203 PS-307740_211
         * expected_result : Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  Rte_Runnable_X_Y_Return\(\) is hit                                                                                                    Where X indicates Software Component type and                                                                                     Y indicates Runnable Entity Name.
         * to be retested on impact : HIL
         * Test Case Status (optional) : Test case is to check the Deadline monitoring functionality of a Runnbale using the generated API
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC02

   .. test_step:: Deadline monitoring of Runnable
      :id: TSTEP_14013040ef4d
      :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
      :action: 1. Set a SW breakpoint at the function definition "Rte_Runnable_X_Y_Return" (in corresponding Core) 2. Set a SW breakpoint at the function call "WdgM_CheckpointReached" inside Rte_Runnable_X_Y_Return (in corresponding Core) 3. Reset and run the SW till it hits the breakpoint at Rte_Runnable_X_Y_Return()                                                                                Where X indicates Software Component type and Y indicates Runnable Entity Name.
      :expected_result: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside  Rte_Runnable_X_Y_Return() is hit                                                                                                    Where X indicates Software Component type and                                                                                     Y indicates Runnable Entity Name.
      :post_condition: none


.. test_case:: Internal Graph Logical Supervision of runnable
   :id: TC_2838758cd0cc
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_5d59656f06d1, SWREQ_d94f3fa17314, SWREQ_d9fde976f43f, SWREQ_72b53f34114e, SWREQ_83491cbc98bf
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Decision Table Testing
   :test_environment: HiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_sfthw_wdgm_supervision_monitoring.pkg
   :comments: none

   Description
   ===========
   Internal Graph Logical Supervision of runnable

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Requirement ID (Link to DOORS) : PS-307740_274  PS-307740_290 PS-307740_253 PS-307740_257 PS-307740_261
         * expected_result : Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside A_Start\(\) and B_Return\(\) is hit                                                                                                    Where A and B indicates the internal transition container name.
         * to be retested on impact : HIL
         * Test Case Status (optional) : Test case is to check the Logical Supervision functionality of a Runnbale using the generated API
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC03

   .. test_step:: Internal Graph Logical Supervision of runnable
      :id: TSTEP_66855d116cd0
      :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
      :action: 1.Set a SW breakpoint at the function definition "A_Start" and “B_Return” (in corresponding Core) 2.Set a SW breakpoint at the function call "WdgM_ CheckpointReached" inside A_Start and B_Return (in corresponding Core). 3.Reset and run the SW till it hits the breakpoint at A_Start() and B_Return()                                                                                          Where A and B indicates Internal Transition  Container Name
      :expected_result: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside A_Start() and B_Return() is hit                                                                                                    Where A and B indicates the internal transition container name.
      :post_condition: none


.. .. test_case:: External Graph Logical Supervision of runnable
   :id: TC_bcee77ca6a91
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_bf19e7f86186, SWREQ_a4e3fd4a9a39, SWREQ_c6297cd7c5e1, SWREQ_3b46d002a896, SWREQ_53277a35fe2a
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: HiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :comments: none

   Description
   ===========
   External Graph Logical Supervision of runnable

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Requirement ID (Link to DOORS) : PS-307740_291  PS-307740_275  PS-307740_254 PS-307740_263 PS-307740_265
         * expected_result : Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside C_Start\(\) and D_Return\(\) is hit                                                                                                    Where C and D indicates the external transition container name.
         * to be retested on impact : HIL
         * Test Case Status (optional) : Test case is to check the Logical Supervision functionality of a Runnbale using the generated API
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC04

   .. test_step:: External Graph Logical Supervision of runnable
      :id: TSTEP_73d835abdfd3
      :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
      :action: 1.Set a SW breakpoint at the function definition "C_Start" and “D_Return” (in corresponding Core) 2.Set a SW breakpoint at the function call "WdgM_ CheckpointReached" inside C_Start and D_Return (in corresponding Core). 3.Reset and run the SW till it hits the breakpoint at C_Start() and D_Return()                                                                                          Where C and D indicates external Transition Container Name
      :expected_result: Step1: Check if the breakpoint at the call of "WdgM_CheckpointReached" inside C_Start() and D_Return() is hit                                                                                                    Where C and D indicates the external transition container name.
      :post_condition: none


.. .. test_case:: Mode Switching Fuctionality
   :id: TC_8e1bdeac3161
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_f673089bbb77, SWREQ_062fdbe4449f, SWREQ_5c1ed47764f8
   :execution_time: none
   :execution_type: Manual
   :applied_test_method: Decision Table Testing
   :test_environment: HiL
   :test_phase: Software Qualification Test
   :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :comments: none

   Description
   ===========
   Mode Switching Fuctionality

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM
         * Requirement ID (Link to DOORS) : PS-307740_276  PS-307740_281 PS-307740_284
         * expected_result : Step1:                                                                                                       Check if the breakpoint at the call of "WdgM_Mainfunction" and “WdgM_SetMode” inside rbf_SftyHw_WdgM_IniEnd\(\) is hit.Check if the mode change is happening.
         * to be retested on impact : HIL
         * Test Case Status (optional) : Test case is to check the Mode Switch functionality of a Runnbale using the generated API
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC05

   .. test_step:: Mode Switching Fuctionality
      :id: TSTEP_c5eb1d0c34dd
      :pre_condition: 1. Execute the code generation, build the SW and flash the SW in the ECU
      :action: 1.Set a SW breakpoint at the function  call “WdgM_Mainfunction” and “WdgM_SetMode”  inside"rbf_SftyHw_WdgM_IniEnd" function. 2.Reset and run the SW till it hits the breakpoint at rbf_SftyHw_WdgM_IniEnd ()
      :expected_result: Step1:                                                                                                       Check if the breakpoint at the call of "WdgM_Mainfunction" and “WdgM_SetMode” inside rbf_SftyHw_WdgM_IniEnd() is hit.Check if the mode change is happening.
      :post_condition: none


.. test_case:: Error Handling Functionality
   :id: TC_cbe99300d327
   :creator: Nandhini Rajarathinam (MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_b00b2376da69, SWREQ_1105e5ca1879, SWREQ_1acc061e662a
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Decision Table Testing
   :test_environment: HiL
   :test_phase: Software Qualification Test
   :pre_condition: 1.Execute the code generation, build the SW and flash the SW in the ECU
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: rbf_sfthw_wdgm_error_handling.pkg
   :comments: none

   Description
   ===========
   Error Handling Functionality

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : rbf_SftyHw_WdgM on Play Area
         * Requirement ID (Link to DOORS) : PS-307740_293  PS-307740_282 PS-307740_286
         * expected_result : Step1:                                                                                                       Check if the breakpoint at the call of  "rbf_SftyHw_WdgM_Cfg_ErrorReaction "  inside rbf_SftyHw_WdgM_Mainfunction\(\) is hit
         * to be retested on impact : HIL
         * Test Case Status (optional) : Test case is to check the Error Handling functionality of a Runnbale using the generated API
         * Test Case Planning / Test Case Result : EXEMPT
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC06

   .. test_step:: Error Handling Functionality
      :id: TSTEP_e2b0034ec20a
      :pre_condition: 1.Execute the code generation, build the SW and flash the SW in the ECU
      :action: 1.Set a SW breakpoint  at the function definition "rbf_SftyHw_WdgM_Mainfunction"                                                                  2.Reset and run the SW till it hits the breakpoint at rbf_SftyHw_WdgM_Mainfunction().                                                                          3.Set the global status is stopped.
      :expected_result: Step1:                                                                                                       Check if the breakpoint at the call of  "rbf_SftyHw_WdgM_Cfg_ErrorReaction "  inside rbf_SftyHw_WdgM_Mainfunction() is hit
      :post_condition: none

.. test_case:: RT Dummy Eval
   :id: TC_ed5f8f7a52ec
   :creator: aed2fe
   :testgoal: none
   :verified_artifact: REQ_3087838da1cf
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Decision Table Testing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: none
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: TC_01_WdgM_SwqtDummy.pkg, TC_01_WdgSConfAdapt_SwqtDummy.pkg, TC_01_WdgDeadline_SwqtDummy.pkg
   :comments: Dummy Test Case for RT
   :layout: test_case

   **Dummy Test Case for RT**

   .. test_step:: Verify rbf_dummy_function_5
      :id: TSTEP_2a38ea7d0fb6
      :pre_condition: none
      :action: Trigger the whole build
      :expected_result: needs.json is created properly
      :post_condition: none
      :layout: test_step
