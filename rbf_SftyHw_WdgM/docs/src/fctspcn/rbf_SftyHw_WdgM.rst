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
   

   .. image:: ./img/rbf_SftyHw_WdgM_OverviewDiagram_GUID_873c4938-37f0-4551-adc8-52428956e5c4.jpg
      :width: 800px
      :alt: rbf_SftyHw_WdgM_OverviewDiagram


#################
Public interfaces
#################

| void A_Start()
| 
| void B_Return()
| 
| void C_Start()
| 
| void D_Return()
| 
| void Rte_Runnable_X_Y_Return()
| 
| void Rte_Runnable_X_Y_Start()
| 
| void rbf_SftyHw_WdgM_IniEnd()
| 
| void rbf_SftyHw_WdgM_Mainfunction()
| 

###################
Required interfaces
###################

| Std_ReturnType WdgM_CheckpointReached(WdgM_SupervisedEntityIdType SEID, WdgM_CheckpointIdType CheckpointID)
| 

##############
Software units
##############

==============================
rbf_SftyHw_WdgM_Mainfunction
==============================

.. design:: rbf_SftyHw_WdgM_Mainfunction
   :id: DESIGN_7498199a4dd8
   :design_level: unit
   :allocates: SWREQ_1105e5ca1879

   *Description:*
   

   .. image:: ./img/rbf_SftyHw_WdgM_Mainfunction_dSD_GUID_5392e668-7842-40e6-a4a0-fc5e9eabd21b.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rbf\_SftyHw\_WdgM\_Mainfunction\_dSD
         * operation : void rbf\_SftyHw\_WdgM\_Mainfunction\(\)
         * allocates : 


====================
rbf_SftyHw_WdgM_Hook
====================

.. design:: A_Start
   :id: DESIGN_38abef7cb30f
   :design_level: unit
   :allocates: SWREQ_d9fde976f43f

   *Description:*
   

   .. image:: ./img/A_Start_dSD_GUID_f2ddaea2-de1a-48da-8390-89bd21b9fe4c.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : A\_Start\_dSD
         * operation : void A\_Start\(\)
         * allocates : 

.. design:: B_Return
   :id: DESIGN_64ad8f079886
   :design_level: unit
   :allocates: SWREQ_d9fde976f43f

   *Description:*
   

   .. image:: ./img/B_Return_dSD_GUID_e0dd393a-3f5b-4695-b1af-b82c17054585.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : B\_Return\_dSD
         * operation : void B\_Return\(\)
         * allocates : 

.. design:: C_Start
   :id: DESIGN_125d0c3c548d
   :design_level: unit
   :allocates: SWREQ_c6297cd7c5e1

   *Description:*
   

   .. image:: ./img/C_Start_dSD_GUID_95e858d1-c61c-44ee-bbc7-073b451080a8.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : C\_Start\_dSD
         * operation : void C\_Start\(\)
         * allocates : 

.. design:: D_Return
   :id: DESIGN_bdba89fb1583
   :design_level: unit
   :allocates: SWREQ_c6297cd7c5e1

   *Description:*
   

   .. image:: ./img/D_Return_dSD_GUID_a1f48009-f1da-480d-a670-7720caf9df98.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : D\_Return\_dSD
         * operation : void D\_Return\(\)
         * allocates : 

.. design:: Rte_Runnable_X_Y_Return
   :id: DESIGN_6811d89ef596
   :design_level: unit
   :allocates: SWREQ_a2dc22185673

   *Description:*
      X represents the software\-component type name.Y represents the runnable entity name.Return function is used for Deadline Monitoring.

   .. image:: ./img/Rte_runnable_X_Y_Return_dSD_GUID_4b645c36-592a-4a7e-ae69-36690bd8a7d6.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : Rte\_runnable\_X\_Y\_Return\_dSD
         * operation : void Rte\_Runnable\_X\_Y\_Return\(\)
         * allocates : 

.. design:: Rte_Runnable_X_Y_Start
   :id: DESIGN_0a4a4dff1b43
   :design_level: unit
   :allocates: SWREQ_9b1568a94429

   *Description:*
      X represents the software\-component type name.Y represents the runnable entity name.Start function is used for Deadline and Alive Monitoring.

   .. image:: ./img/Rte_runnable_X_Y_Start_dSD_GUID_5eb9217d-17b7-4c30-a052-bf995d076543.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : Rte\_runnable\_X\_Y\_Start\_dSD
         * operation : void Rte\_Runnable\_X\_Y\_Start\(\)
         * allocates : 


===================
rbf_SftyHw_WdgM_Ini
===================

.. design:: rbf_SftyHw_WdgM_IniEnd
   :id: DESIGN_23a42e7a0084
   :design_level: unit
   :allocates: SWREQ_5c1ed47764f8

   *Description for this design for RT Testing:*
   

   .. image:: ./img/rbf_SftyHw_WdgM_IniEnd_GUID_c90ac4c2-3640-4837-952b-067008bfed30.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rbf\_SftyHw\_WdgM\_IniEnd
         * operation : void rbf\_SftyHw\_WdgM\_IniEnd\(\)
         * allocates : 

.. .. design:: rbf_SftyHw_WdgM_dummy
   :id: DESIGN_d0a4412f930d
   :design_level: unit
   :allocates:  SWREQ_6cd263d67a5e

   *Description:*

.. .. design:: rbf_dummy_function_5
   :id: DESIGN_f09a2c9260a2
   :design_level: unit
   :allocates: SWREQ_379dfc9ce9ee
   :template: detailed_design_template

   *Description:*

.. design:: rbf_dummy_function_6
   :id: DESIGN_ac258c8a3f44
   :design_level: unit
   :allocates: REQ_3087838da1cf
   :layout: design
   :template: detailed_design_template

   *Description:*
