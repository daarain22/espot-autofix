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
   

   .. image:: ./resources/rba_WdgAlv_OverviewDiagram_GUID_ca6bb3a8-29b3-47d6-bc06-12f60e0488f6.jpg
      :width: 800px
      :alt: rba_WdgAlv_OverviewDiagram


#################
Public interfaces
#################

| void rba_WdgAlv_10ms_SEID2_Proc()
| 
| void rba_WdgAlv_1ms_SEID1_Proc()
| 
| void rba_WdgAlv_Bg_SEID0_Proc()
| 
| void rba_WdgAlv_GetVersionInfo(Std_VersionInfoType VersionInfoPtr)
| 
| void rba_WdgAlv_SetMode()
| 

###################
Required interfaces
###################

| Std_ReturnType WdgM_CheckPointReached(WdgM_SupervisedEntityIdType SEID, WdgM_CheckpointIdType CPID)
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

==========
rba_WdgAlv
==========

RhpString RBA_WDGALV_AR_RELEASE_MAJOR_VERSION

RhpString RBA_WDGALV_AR_RELEASE_MINOR_VERSION

RhpString RBA_WDGALV_AR_RELEASE_REVISION_VERSION

RhpString RBA_WDGALV_INSTANCE_ID

RhpString RBA_WDGALV_MODULE_ID

RhpString RBA_WDGALV_SW_MAJOR_VERSION

RhpString RBA_WDGALV_SW_MINOR_VERSION

RhpString RBA_WDGALV_SW_PATCH_VERSION


==========================
rba_WdgAlv_10ms_SEID2_Proc
==========================

.. design:: rba_WdgAlv_10ms_SEID2_Proc
   :id: DESIGN_d6deba58744b
   :design_level: unit
   :allocates: SWREQ_efd6c126dbc5

   *Description:*
   

   .. image:: ./resources/rba_WdgAlv_10ms_SEID2_Proc_dSD_GUID_017bd66d-2f70-43b2-9b6b-a9ae8763a5bd.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgAlv\_10ms\_SEID2\_Proc\_dSD
         * operation : void rba\_WdgAlv\_10ms\_SEID2\_Proc\(\)

==========================
rba_WdgAlv_1ms_SEID2_Proc
==========================

.. design:: rba_WdgAlv_1ms_SEID1_Proc
   :id: DESIGN_50b7f2ce58e1
   :design_level: unit
   :allocates: SWREQ_efd6c126dbc5

   *Description:*
   

   .. image:: ./resources/rba_WdgAlv_1ms_SEID1_Proc_dSD_GUID_60a83977-e4bd-408b-a768-ef3becf0fda6.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgAlv\_1ms\_SEID1\_Proc\_dSD
         * operation : void rba\_WdgAlv\_1ms\_SEID1\_Proc\(\)

==========================
rba_WdgAlv_Bg_SEID2_Proc
==========================

.. design:: rba_WdgAlv_Bg_SEID0_Proc
   :id: DESIGN_a189bd6ed052
   :design_level: unit
   :allocates: SWREQ_efd6c126dbc5

   *Description:*
   

   .. image:: ./resources/rba_WdgAlv_Bg_SEID0_Proc_dSD_GUID_16a152b2-2e0d-4002-9a08-315f61fa598d.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgAlv\_Bg\_SEID0\_Proc\_dSD
         * operation : void rba\_WdgAlv\_Bg\_SEID0\_Proc\(\)

==========================
rba_WdgAlv_GetVersionInfo
==========================

.. design:: rba_WdgAlv_GetVersionInfo
   :id: DESIGN_97b8bbd4a06c
   :design_level: unit
   :allocates: SWREQ_a2b18a0cecd3

   *Description:*
   

   .. image:: ./resources/rba_WdgAlv_GetVersionInfo_dSD_GUID_f2644b10-8b11-4a65-8e88-dc5a16246b2a.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgAlv\_GetVersionInfo\_dSD
         * operation : void rba\_WdgAlv\_GetVersionInfo\(Std\_VersionInfoType VersionInfoPtr\)

==========================
rba_WdgAlv_SetMode
==========================

.. design:: rba_WdgAlv_SetMode
   :id: DESIGN_99b88ded5caf
   :design_level: unit
   :allocates: SWREQ_1462e917c01d

   *Description:*
   

   .. image:: ./resources/rba_WdgAlv_SetMode_dSD_GUID_0ba4d093-a0ef-4a23-a97d-81b10badcae5.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgAlv\_SetMode\_dSD
         * operation : void rba\_WdgAlv\_SetMode\(\)

==========================
rba_WdgAlv_Test
==========================

.. design:: rba_WdgAlv_Test
   :id: DESIGN_112ef85afc29
   :design_level: unit
   :allocates: SWREQ_1462e917c01d
   
   *Description:*

   .. uml:: ./resources/rba_WdgAlv_Test_dSD.puml
   
   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgAlv\_Test\_dSD
         * operation : void rba\_WdgAlv\_Test\(\)




RhpString RBA_WDGALV_E_INV_POINTER

RhpString RBA_WDGALV_E_WDGM_NOT_INIT


