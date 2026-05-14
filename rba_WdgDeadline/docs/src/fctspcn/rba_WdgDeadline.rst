**********************
Detailed Design Module
**********************

########
Overview
########

SwComponent is used to represent FC, FC-ARA, FC-ARB, e.t.c which are the Functional Component in MSR . It is also used to Specify the Atomic SW-C in AUTOSAR.

###############################
Document Specific Abbreviations
###############################

###########
Description
###########

.. note:: Overview Diagram

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_OverviewDiagram_GUID_873c4938-37f0-4551-adc8-52428956e5c4.jpg
      :width: 800px
      :alt: rba_WdgDeadline_OverviewDiagram


#################
Public interfaces
#################

| void rba_WdgDeadline_Application0_Task0_Proc()
| 
| void rba_WdgDeadline_Application0_Task1_Proc()
| 
| void rba_WdgDeadline_Application0_Task3_Proc()
| 
| void rba_WdgDeadline_Application0_Task4_Proc()
| 
| void rba_WdgDeadline_Application0_Task5_Proc()
| 
| void rba_WdgDeadline_Application0_Task6_Proc()
| 
| void rba_WdgDeadline_GetVersionInfo(Std_VersionInfoType VersionInfoPtr)
| 
| void rba_WdgDeadline_MainFunction()
| 
| void rba_WdgDeadline_SetMode()
| 

###################
Required interfaces
###################

| Std_ReturnType WdgM_CheckpointReached(WdgM_SupervisedEntityIdType SEID, WdgM_CheckpointIdType CheckpointID)
| 
| Std_ReturnType WdgM_GetGlobalStatus(WdgM_GlobalStatusType Status)
| 
| Std_ReturnType WdgM_GetLocalStatus(WdgM_SupervisedEntityIdType SEID, WdgM_LocalStatusType Status)
| 
| Std_ReturnType WdgM_GetMode(WdgM_ModeType Mode)
| 
| Std_ReturnType WdgM_SetMode(WdgM_ModeType Mode, uint16 CallerID)
| 

##############
Software units
##############

===============
rba_WdgDeadline
===============

RhpString RBA_WDGDEADLINE_AR_RELEASE_MINOR_VERSION

RhpString RBA_WDGDEADLINE_AR_RELEASE_REVISION_VERSION

RhpString RBA_WDGDEADLINE_INSTANCE_ID

RhpString RBA_WDGDEADLINE_MODULE_ID

RhpString RBA_WDGDEADLINE_SW_MAJOR_VERSION

RhpString RBA_WDGDEADLINE_SW_MINOR_VERSION

RhpString RBA_WDGDEADLINE_SW_PATCH_VERSION

RhpString RBA_WDGDEADLINE_VENDOR_ID


===================
rba_WdgDeadline_Cfg
===================

.. design:: rba_WdgDeadline_Application0_Task0_Proc
   :id: DESIGN_61a93edf2e3a
   :design_level: unit
   :allocates: SWREQ_00796c161f97

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_Application0_Task0_Proc_dSD_GUID_5eb9217d-17b7-4c30-a052-bf995d076543.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_Application0\_Task0\_Proc\_dSD
         * operation : void rba\_WdgDeadline\_Application0\_Task0\_Proc\(\)
         * allocates : 

.. design:: rba_WdgDeadline_Application0_Task1_Proc
   :id: DESIGN_98937090bd4f
   :design_level: unit
   :allocates: SWREQ_00796c161f97

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_Application0_Task1_Proc_dSD_GUID_4c327fc6-abd8-4889-ba57-a15acf664b53.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_Application0\_Task1\_Proc\_dSD
         * operation : void rba\_WdgDeadline\_Application0\_Task1\_Proc\(\)
         * allocates : 

.. design:: rba_WdgDeadline_Application0_Task3_Proc
   :id: DESIGN_5c8bc47eae5e
   :design_level: unit
   :allocates: SWREQ_00796c161f97

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_Application0_Task3_Proc_dSD_GUID_7cd10053-408e-4a4f-91fb-40c1856c2bd5.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_Application0\_Task3\_Proc\_dSD
         * operation : void rba\_WdgDeadline\_Application0\_Task3\_Proc\(\)
         * allocates : 

.. design:: rba_WdgDeadline_Application0_Task4_Proc
   :id: DESIGN_c3c8c8666b4f
   :design_level: unit
   :allocates: SWREQ_00796c161f97

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_Application0_Task4_Proc_dSD_GUID_068aa38d-87a2-43c2-8615-293c92acf7b2.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_Application0\_Task4\_Proc\_dSD
         * operation : void rba\_WdgDeadline\_Application0\_Task4\_Proc\(\)
         * allocates : 

.. design:: rba_WdgDeadline_Application0_Task5_Proc
   :id: DESIGN_1be6e6a80def
   :design_level: unit
   :allocates: SWREQ_00796c161f97

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_Application0_Task5_Proc_dSD_GUID_5d8380ad-1d0e-41d7-b1c7-87cfeb694390.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_Application0\_Task5\_Proc\_dSD
         * operation : void rba\_WdgDeadline\_Application0\_Task5\_Proc\(\)
         * allocates : 

.. design:: rba_WdgDeadline_Application0_Task6_Proc
   :id: DESIGN_99e804d0cd2f
   :design_level: unit
   :allocates: SWREQ_00796c161f97

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_Application0_Task6_Proc_dSD_GUID_4b645c36-592a-4a7e-ae69-36690bd8a7d6.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_Application0\_Task6\_Proc\_dSD
         * operation : void rba\_WdgDeadline\_Application0\_Task6\_Proc\(\)
         * allocates : 

.. design:: rba_WdgDeadline_GetVersionInfo
   :id: DESIGN_c7df8e118a48
   :design_level: unit
   :allocates: SWREQ_393693e8d0ed

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_GetVersionInfo_dSD_GUID_273c9150-4e46-441f-9b6e-e91f20f5acd0.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_GetVersionInfo\_dSD
         * operation : void rba\_WdgDeadline\_GetVersionInfo\(Std\_VersionInfoType VersionInfoPtr\)
         * allocates : 

.. design:: rba_WdgDeadline_MainFunction
   :id: DESIGN_55b864dbd5bc
   :design_level: unit
   :allocates: SWREQ_49adf74f63fc

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_MainFunction_dSD_GUID_98284648-0c55-4e6d-b0e4-1999b2e953db.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_MainFunction\_dSD
         * operation : void rba\_WdgDeadline\_MainFunction\(\)
         * allocates : 

.. design:: rba_WdgDeadline_SetMode
   :id: DESIGN_071ab22f0f8d
   :design_level: unit
   :allocates: SWREQ_0d10b82fa92c

   *Description:*
   

   .. image:: ./resources/rba_WdgDeadline_SetMode_dSD_GUID_ec2a8a0e-5fe3-4606-930e-2876ee03e9dc.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_SetMode\_dSD
         * operation : void rba\_WdgDeadline\_SetMode\(\)
         * allocates : 


==========================
rba_WdgDeadline_Test
==========================

.. design:: rba_WdgDeadline_Test
   :id: DESIGN_f1e1c96129f6
   :design_level: unit
   :allocates: SWREQ_0d10b82fa92c
   
   *Description:*

   .. uml:: ./resources/rba_WdgDeadline_Test_dSD.puml
   
   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgDeadline\_Test\_dSD
         * operation : void rba\_WdgDeadline\_Test\(\)
         * allocates : 




RhpString RBA_WDGDEADLINE_E_INV_POINTER

RhpString RBA_WDGDEADLINE_E_WDGM_NOT_INIT


