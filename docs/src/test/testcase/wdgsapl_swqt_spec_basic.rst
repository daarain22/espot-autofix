***********************************
Test Cases: wdgsapl_swqt_spec_basic
***********************************

##################
List of Test Cases
##################

.. needtable:: Overview of Test Cases
   :types: test_case
   :filter: docname == "docs/src/test/testcase/wdgsapl_swqt_spec_basic"
   :style: table
   :columns: id, title, verified_artifact
   :sort: title


#############
Detailed View
#############

.. test_case:: Watchdog Monitoring
   :id: TC_3bf9200aee0c
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_b335198105b3, SWREQ_b911a01812af, SWREQ_3463d6b8ee6a, SWREQ_1df50b340797, SWREQ_04883b19ee67, SWREQ_fb0cd906f0b5, SWREQ_82cf0b7c0576, SWREQ_3137970cae44, SWREQ_6b6eb8acf5b4, SWREQ_9b1568a94429, SWREQ_dc333fe4997f, SWREQ_0c8e122f55f2, SWREQ_5425993f2873, SWREQ_a2dc22185673, SWREQ_5d59656f06d1, SWREQ_d94f3fa17314, SWREQ_d9fde976f43f, SWREQ_72b53f34114e, SWREQ_83491cbc98bf, SWREQ_bf19e7f86186, SWREQ_a4e3fd4a9a39, SWREQ_c6297cd7c5e1, SWREQ_3b46d002a896, SWREQ_53277a35fe2a, SWREQ_f673089bbb77, SWREQ_062fdbe4449f, SWREQ_5c1ed47764f8, SWREQ_b00b2376da69, SWREQ_1105e5ca1879, SWREQ_1acc061e662a
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Switch on the ECU (T15 = ON) and Flash the software
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: TA_SwPkg_1.pkg
   :comments: none

   Description
   ===========
   Watchdog Monitoring

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : WdgS,WdgSApl
         * Requirement ID (Link to DOORS) : PS-58ba6_3236 PS-58ba6_3237 PS-58ba6_3239 PS-88781_52 PS-88781_53 PS-88781_54 PS-307740_288 PS-307740_272 PS-307740_201 PS-307740_237 PS-307740_289 PS-307740_273 PS-307740_203 PS-307740_211                                                      PS-307740_274  PS-307740_290 PS-307740_253 PS-307740_257 PS-307740_261                           PS-307740_291  PS-307740_275  PS-307740_254 PS-307740_263 PS-307740_265                      PS-307740_276  PS-307740_281 PS-307740_284                    PS-307740_293  PS-307740_282 PS-307740_286
         * expected_result : Check WdgM_Mode \!= WdgMConf_WdgMMode_Initial \(0\) \( WdgM_Mode = 1 Mode identifier of the "Run" mode\) Check the WdgM_GlobalStatus = 0  Check the WdgM_SupervisedEntityDyn\[ SEID \].NewLocalStatus == 0 Check the structure "rba_Reset_Env_pst" doesn\'t have any entries related to watchdog reset or trap Check the following variables,   \- WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredSupervisedEntityId_t == WDGM_RB_MAX_SUPERVISEDENTITYID \(255\)   \- WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredCheckpointId_t         == WDGM_RB_MAX_CHECKPOINTID \(255\)   \- WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalCheckpointId == WDGM_RB_MAX_SUPERVISEDENTITYID \(255\)   \- WdgM_Rb_FirstExpiredEntityInfo_st.FirstElapsedCounterValue          == WDGM_PRV_C_ZERO \(0\)   \- WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredLocation_t               == WDGM_RB_DEFAULT_EXPIREDLOCATION \(0\)   \- WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredModeId                   == WDGM_RB_MAX_MODEID \(255\) Check the WdgM_MainFunction_Cnt_u32 = non zero counter \(in sync with OS 10ms counter if WdgM_MainFunction is scheduled in 10ms raster\) Deadline Monitoring: Check the WdgM_RunningCounterValue\[ i \] \- Non Zero changing values.     where i \-\> number of deadline supervisions in the current mode Alive monitoring:  WdgM_SupervisedEntityDyn\[ SEID \].IndividualAliveUpdateCtr == Non Zero changing values. \-\> SEID \- ID of each supervised entity which is being monitored using Alive supervision
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : OPEN
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC01

   .. test_step:: Watchdog Monitoring
      :id: TSTEP_463818c4a44e
      :pre_condition: Switch on the ECU (T15 = ON) and Flash the software
      :action: Reset and run the software
      :expected_result: Check WdgM_Mode != WdgMConf_WdgMMode_Initial (0) ( WdgM_Mode = 1 Mode identifier of the "Run" mode) Check the WdgM_GlobalStatus = 0  Check the WdgM_SupervisedEntityDyn[ SEID ].NewLocalStatus == 0 Check the structure "rba_Reset_Env_pst" doesn\'t have any entries related to watchdog reset or trap Check the following variables,   - WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredSupervisedEntityId_t == WDGM_RB_MAX_SUPERVISEDENTITYID (255)   - WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredCheckpointId_t         == WDGM_RB_MAX_CHECKPOINTID (255)   - WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalCheckpointId == WDGM_RB_MAX_SUPERVISEDENTITYID (255)   - WdgM_Rb_FirstExpiredEntityInfo_st.FirstElapsedCounterValue          == WDGM_PRV_C_ZERO (0)   - WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredLocation_t               == WDGM_RB_DEFAULT_EXPIREDLOCATION (0)   - WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredModeId                   == WDGM_RB_MAX_MODEID (255) Check the WdgM_MainFunction_Cnt_u32 = non zero counter (in sync with OS 10ms counter if WdgM_MainFunction is scheduled in 10ms raster) Deadline Monitoring: Check the WdgM_RunningCounterValue[ i ] - Non Zero changing values.     where i -> number of deadline supervisions in the current mode Alive monitoring:  WdgM_SupervisedEntityDyn[ SEID ].IndividualAliveUpdateCtr == Non Zero changing values. -> SEID - ID of each supervised entity which is being monitored using Alive supervision
      :post_condition: none


.. test_case:: Watchdog Monitoring Failure
   :id: TC_9942c17a7509
   :creator: Nandhini Rajarathinam(MS/EES2-PS)
   :testgoal: none
   :verified_artifact: SWREQ_b335198105b3, SWREQ_b911a01812af, SWREQ_3463d6b8ee6a, SWREQ_1df50b340797, SWREQ_04883b19ee67, SWREQ_fb0cd906f0b5
   :execution_time: none
   :execution_type: Automation
   :applied_test_method: Error Guessing
   :test_environment: PiL
   :test_phase: Software Qualification Test
   :pre_condition: Add a test code as below 1. a. Modify maximum margin for deadline: say "0.000019" for 10ms task in rba_WdgSConfAdapt_WdgM_Forward.ext     b. Start the generation phase                                                      or 2. a. Define a global variable \'testDeadlineFail\' in rba_WdgDeadline_Cfg.c     b. initialize \'testDeadlineFail\' to zero     c. Add the below example code in any of the API\'s of rba_WdgDeadline_Cfg.c               if (testDeadlineFail < 50)                  {                                     WdgM_CheckpointReached(SEID, CPID);                          testDeadlineFail++;                         }            Where SEID - > WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw                      CPID - > WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_Locked_X(X=1ms,10ms,or Bg)
   :post_condition: none
   :constants: none
   :parameters: none
   :variables: none
   :testscript: TA_SwPkg_2.pkg
   :comments: none

   Description
   ===========
   Watchdog Monitoring Failure

   .. admonition:: Migration

      .. hlist::

         * Test area(optional) : WdgS,WdgSApl
         * Requirement ID (Link to DOORS) : PS-58ba6_3236 PS-58ba6_3237 PS-58ba6_3239 PS-88781_52 PS-88781_53 PS-88781_54
         * expected_result : Check the WdgM_GlobalStatus = 3 Check WdgM_SupervisedEntityDyn\[ SEID \].NewLocalStatus == 2        SEID = ID of WdgMSupervisedEntity_Bsw Deadline Failure: Check the following variables     WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredLocation_t =2 or 3    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredModeId  =Id of the WdgM Mode in  which failure was detected    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredSupervisedEntityId_t=Id of Supervised Entity whose Deadline Supervision has failed    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredCheckpointId_t=Id of the Checkpoint referenced as Start Checkpoint in failed Deadline Supervision.    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalSupervisedEntityId= Not applicable for Deadline Supervision    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalCheckpointId=Id of the Checkpoint referenced as Stop Checkpoint in failed Deadline Supervision.    WdgM_Rb_FirstExpiredEntityInfo_st.FirstElapsedCounterValue=value in ticks reported which caused a failure.    Check WdgM_RunningCounterValue\[ i \] == Fixed value; The counter should not be incrementing. It can be any value, but not incrementing.    where i \- number of Deadline supervisions in the current mode Alive Failure:  Check the following variables    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredLocation_t=1   WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredModeId=Id of the WdgM Mode in  which failure was detected.    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredSupervisedEntityId_t = Id of Supervised Entity whose Alive Supervision has failed.   WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredCheckpointId_t= Id of the Checkpoint referenced in failed Alive Supervision.   WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalSupervisedEntityId=Not applicable for Alive Supervision   WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalCheckpointId=Not applicable for Alive Supervision   WdgM_Rb_FirstExpiredEntityInfo_st.FirstElapsedCounterValue= 0 \- Not applicable for Alive Supervision  Check WdgM_SupervisedEntityDyn\[ SEID \].IndividualAliveUpdateCtr == Fixed value
         * to be retested on impact : to be checked
         * Test Case Status (optional) :
         * Test Case Planning / Test Case Result : OPEN
         * Details of test results (only for manual test execution, optional) :
         * Test case ID : TC02

   .. test_step:: Watchdog Monitoring Failure
      :id: TSTEP_fca74f3542ca
      :pre_condition: Add a test code as below 1. a. Modify maximum margin for deadline: say "0.000019" for 10ms task in rba_WdgSConfAdapt_WdgM_Forward.ext     b. Start the generation phase                                                      or 2. a. Define a global variable \'testDeadlineFail\' in rba_WdgDeadline_Cfg.c     b. initialize \'testDeadlineFail\' to zero     c. Add the below example code in any of the API\'s of rba_WdgDeadline_Cfg.c               if (testDeadlineFail < 50)                  {                                     WdgM_CheckpointReached(SEID, CPID);                          testDeadlineFail++;                         }            Where SEID - > WdgMConf_WdgMSupervisedEntity_WdgMSupervisedEntity_Bsw                      CPID - > WdgMConf_WdgMCheckpoint_SE_WdgMCheckpoint_Locked_X(X=1ms,10ms,or Bg)
      :action: Reset and run the software
      :expected_result: Check the WdgM_GlobalStatus = 3 Check WdgM_SupervisedEntityDyn[ SEID ].NewLocalStatus == 2        SEID = ID of WdgMSupervisedEntity_Bsw Deadline Failure: Check the following variables     WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredLocation_t =2 or 3    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredModeId  =Id of the WdgM Mode in  which failure was detected    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredSupervisedEntityId_t=Id of Supervised Entity whose Deadline Supervision has failed    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredCheckpointId_t=Id of the Checkpoint referenced as Start Checkpoint in failed Deadline Supervision.    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalSupervisedEntityId= Not applicable for Deadline Supervision    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalCheckpointId=Id of the Checkpoint referenced as Stop Checkpoint in failed Deadline Supervision.    WdgM_Rb_FirstExpiredEntityInfo_st.FirstElapsedCounterValue=value in ticks reported which caused a failure.    Check WdgM_RunningCounterValue[ i ] == Fixed value; The counter should not be incrementing. It can be any value, but not incrementing.    where i - number of Deadline supervisions in the current mode Alive Failure:  Check the following variables    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredLocation_t=1   WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredModeId=Id of the WdgM Mode in  which failure was detected.    WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredSupervisedEntityId_t = Id of Supervised Entity whose Alive Supervision has failed.   WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredCheckpointId_t= Id of the Checkpoint referenced in failed Alive Supervision.   WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalSupervisedEntityId=Not applicable for Alive Supervision   WdgM_Rb_FirstExpiredEntityInfo_st.FirstExpiredAdditionalCheckpointId=Not applicable for Alive Supervision   WdgM_Rb_FirstExpiredEntityInfo_st.FirstElapsedCounterValue= 0 - Not applicable for Alive Supervision  Check WdgM_SupervisedEntityDyn[ SEID ].IndividualAliveUpdateCtr == Fixed value
      :post_condition: none

.. test_case:: TC_SwPkg3
   :id: TC_9b335434b95c
   :creator: taskforce
   :testgoal:
   :verified_artifact: REQ_3087838da1cf
   :execution_time:
   :execution_type: Automation
   :applied_test_method: Decision Table Testing
   :test_environment: SiL
   :test_phase: Software Qualification Test
   :pre_condition: -
   :post_condition: -
   :constants:
   :parameters:
   :variables:
   :testscript: TA_SwPkg_3.pkg
   :comments: -

   Description
   ===========

   .. test_step:: TC_SwPkg3_Step_1
      :id: TStep_4863258a90d6
      :pre_condition: -
      :action: -
      :expected_result: -
      :post_condition: -

.. test_case:: TC_SwPkg4
   :id: TC_6b9927faf2ec
   :creator: taskforce
   :testgoal: -
   :verified_artifact: REQ_3087838da1cf
   :execution_time:
   :execution_type: Automation
   :applied_test_method: Boundary Value Analysis
   :test_environment: SiL
   :test_phase: Software Qualification Test
   :pre_condition: -
   :post_condition: -
   :constants:
   :parameters:
   :variables:
   :testscript: TA_SwPkg_4.pkg
   :comments:

   Description
   ===========

   .. test_step:: TC_SwPkg4_Step_1
      :id: TStep_267c7fbe916e
      :pre_condition: -
      :action: -
      :expected_result: -
      :post_condition:
