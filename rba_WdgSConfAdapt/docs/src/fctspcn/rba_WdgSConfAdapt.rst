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
      Class Diagram in the Software component, is used to specify the dependecies from/to this SwComponent. It is also used to specify the interfaces that are provided and required by this SwComponent.Target of this Diagram is :-1. Decomposition of sw component into files.2. Variables and functions defined by the files (type of variable as well of signature of function shall be defined).3. Depiction of which files realize the ProvideInterface class(es).4. Depiction of dependency of the SwComponent to the RequiredInterfaces class(es).

   .. image:: ./img/rba_WdgSConfAdapt_OverviewDiagram_GUID_4d2063dc-35a1-4389-910c-9f17c1495223.jpg
      :width: 800px
      :alt: rba_WdgSConfAdapt_OverviewDiagram


#################
Public interfaces
#################

| void Operation1(int argument_2, int argument_3, int argument_4)
| 

###################
Required interfaces
###################


##############
Software units
##############

===============================
rba_WdgSConfAdapt_WdgIf_Forward
===============================

.. design:: createWdgIf
   :id: DESIGN_f865b9b52130
   :design_level: unit
   :allocates: SWREQ_dd0841b713e9

   *Description:*
   

   .. image:: ./img/createWdgIf_dSD_GUID_54e7a673-e7e8-4c74-b04d-a80d8cba676a.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : createWdgIf\_dSD
         * operation :  createWdgIf\(\)
         * allocates : 


.. design:: createWdgIfGeneralFixed
   :id: DESIGN_6100c0330f9c
   :design_level: unit
   :allocates: SWREQ_dd0841b713e9

   *Description:*
   

   .. image:: ./img/createWdgIfGeneralFixed_dSD_GUID_551d22bb-a906-454d-8c36-9e6df5197488.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : createWdgIfGeneralFixed\_dSD
         * operation :  createWdgIfGeneralFixed\(\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_WdgIfConfigsetVariable_Forward
   :id: DESIGN_11b6b891d0eb
   :design_level: unit
   :allocates: SWREQ_dd0841b713e9

   *Description:*
      This is the function to forward variable configurations inside WdgIf config set container

   .. image:: ./img/rba_WdgSConfAdapt_WdgIfConfigsetVariable_Forward_dSD_GUID_713f57c5-706e-4d77-99bd-31670bba4d63.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgIfConfigsetVariable\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgIfConfigsetVariable\_Forward\(Autosar arg1\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_WdgIfFixed_Forward
   :id: DESIGN_420ef20dee79
   :design_level: unit
   :allocates: SWREQ_dd0841b713e9

   *Description:*
   

   .. image:: ./img/rba_WdgSConfAdapt_WdgIfFixed_Forward_dSD_GUID_ea186e05-f156-4b94-8697-46979c08a2a7.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgIfFixed\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgIfFixed\_Forward\(Autosar arg1\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_WdgIfGeneralVariable_Forward
   :id: DESIGN_65ade9112a06
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_b7a141d212f8, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e

   *Description:*
      This is the function to forward variable configurations inside WdgIfGeneral container

   .. image:: ./img/rba_WdgSConfAdapt_WdgIfGeneralVariable_Forward_dSD_GUID_9a892b12-131a-43e3-897c-bb39583b6490.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgIfGeneralVariable\_Forward\_dSD
         * operation : void rba\_WdgSConfAdapt\_WdgIfGeneralVariable\_Forward\(Autosar arg1\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_4018,PS\-681a0\_4117,PS\-681a0\_4118,PS\-681a0\_4119,PS\-681a0\_3683,PS\-681a0\_3687,PS\-681a0\_3900

.. design:: rba_WdgSConfAdapt_WdgIfVariable_Forward
   :id: DESIGN_6ca62d6f3469
   :design_level: unit
   :allocates: SWREQ_dd0841b713e9

   *Description:*
   

   .. image:: ./img/rba_WdgSConfAdapt_WdgIfVariable_Forward_dSD_GUID_2012bf6a-93f1-4127-a270-152621a1a304.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgIfVariable\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgIfVariable\_Forward\(Autosar arg1\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_WdgIf_CreateWdgIfDeviceVariable_Fwd
   :id: DESIGN_df7499cd009f
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_b7a141d212f8, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e

   *Description:*
      Function to decide on creation of WdgIfDevices based on the Cpu type configured

   .. image:: ./img/rba_WdgSConfAdapt_WdgIf_CreateWdgIfDeviceVariable_Fwd_dSD_GUID_5bafaf98-6be1-45e6-be8c-360ca94cfad3.jpg
      :width: 400px

   *ActivityOfSubactivity_34*

   .. image:: ./img/ActivityOfSubactivity_34_GUID_a01280bd-cb0b-4f68-ad08-7bac8da85d72.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgIf\_CreateWdgIfDeviceVariable\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgIf\_CreateWdgIfDeviceVariable\_Fwd\(Autosar arg1, int index, String cputype\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_4018,PS\-681a0\_4117,PS\-681a0\_4118,PS\-681a0\_4119,PS\-681a0\_3683,PS\-681a0\_3687,PS\-681a0\_3900

.. design:: rba_WdgSConfAdapt_WdgIf_Forward
   :id: DESIGN_c52085770084
   :design_level: unit
   :allocates: SWREQ_dd0841b713e9

   *Description:*
      his is the main function for forwarding called from rba\_WdgSConfAdapt\_WdgIf\_Forward.oaw.

   .. image:: ./img/rba_WdgSConfAdapt_WdgIf_Forward_dSD_GUID_8ae91133-8c04-4981-b141-63b62906d4ae.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgIf\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgIf\_Forward\(Autosar arg1\)
         * allocates : 


==============================
rba_WdgSConfAdapt_WdgM_Forward
==============================


.. design:: rba_WdgSConfAdapt_WdgMConfigSetCreate_Fwd
   :id: DESIGN_df88076faabc
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      Creates WdgMConfigSet container with the shortname 'WdgMConfigSet'

   .. image:: ./img/rba_WdgSConfAdapt_WdgMConfigSetCreate_Fwd_dSD_GUID_850083f0-bf6c-44de-9e2f-78333db5c56e.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMConfigSetCreate\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMConfigSetCreate\_Fwd\(Autosar arg1\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968

.. design:: rba_WdgSConfAdapt_WdgMConfigSetFixed_Fwd
   :id: DESIGN_09eaf0948acd
   :design_level: unit
   :allocates: SWREQ_84ea063c507c

   *Description:*
      This is the function to forward fixed configurations inside WdgMConfigSet

   .. image:: ./img/rba_WdgSConfAdapt_WdgMConfigSetFixed_Fwd_dSD_GUID_9889c504-892f-4f12-be6d-f6e95860d3ee.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMConfigSetFixed\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMConfigSetFixed\_Fwd\(Autosar arg1, Set WdgMConfigSet\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_WdgMConfigSetVariable_Fwd
   :id: DESIGN_0dc605ec03fa
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      This is the function to forward variable configurations inside WdgMConfigSet container

   .. image:: ./img/rba_WdgSConfAdapt_WdgMConfigSetVariable_Fwd_dSD_GUID_5ac01264-6e19-4814-96ef-7b8887fbe015.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMConfigSetVariable\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMConfigSetVariable\_Fwd\(Autosar arg1\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968

.. design:: rba_WdgSConfAdapt_WdgMFixed_Forward
   :id: DESIGN_4bdfe7887a2a
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      This is the function to forward fixed configurations

   .. image:: ./img/rba_WdgSConfAdapt_WdgMFixed_Forward_dSD_GUID_bdde1fc0-a10b-4589-86e7-e9cf5c6db80a.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMFixed\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMFixed\_Forward\(Autosar arg1\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968

.. design:: rba_WdgSConfAdapt_WdgMGeneralFixed_Fwd
   :id: DESIGN_faa9f629ba5d
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      This is the function to forward fixed configurations inside WdgMGeneral container

   .. image:: ./img/rba_WdgSConfAdapt_WdgMGeneralFixed_Fwd_dSD_GUID_6777f036-d519-4615-8b09-98a466d76e54.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMGeneralFixed\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMGeneralFixed\_Fwd\(Autosar arg1\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968

.. design:: rba_WdgSConfAdapt_WdgMGeneralVariable_Fwd
   :id: DESIGN_56c011fce47b
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      This is the function to forward variable configurations inside WdgMGeneral container

   .. image:: ./img/rba_WdgSConfAdapt_WdgMGeneralVariable_Fwd_dSD_GUID_7b5e6b48-258a-419c-8b4c-1a10c1506d71.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMGeneralVariable\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMGeneralVariable\_Fwd\(Autosar arg1\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968

.. design:: rba_WdgSConfAdapt_WdgMModeAliveSup_Fwd
   :id: DESIGN_739262776ede
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      Forward Alive parameters under RUN mode

   .. image:: ./img/rba_WdgSConfAdapt_WdgMModeAliveSup_Fwd_dSD_GUID_6f403c47-dede-4d84-b8e8-9458b98d7d50.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMModeAliveSup\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMModeAliveSup\_Fwd\(Autosar arg1, String wdgmmode, WdgMConfigSet configname\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968

.. design:: rba_WdgSConfAdapt_WdgMModeDeadlineSup_Fwd
   :id: DESIGN_11e91a78acfc
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      creation and forwarding of Deadline Supervisions under 'Run' mode

   .. image:: ./img/rba_WdgSConfAdapt_WdgMModeDeadlineSup_Fwd_dSD_GUID_75a1b29d-da8b-4aaa-9e29-9397521aca59.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMModeDeadlineSup\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMModeDeadlineSup\_Fwd\(Autosar arg1, String wdgmmode, WdgMConfigSet configname\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968

.. design:: rba_WdgSConfAdapt_WdgMMode_Fwd
   :id: DESIGN_f2408c1685b4
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      Forward the Mode parameters to WdgM

   .. image:: ./img/rba_WdgSConfAdapt_WdgMMode_Fwd_dSD_GUID_c8d3342d-d270-4e26-b262-be3db5cad420.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMMode\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMMode\_Fwd\(Autosar arg1, Set WdgMConfigSet, String wdgmmode, int modeid\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968


.. design:: rba_WdgSConfAdapt_WdgMSupervisedEntity_Fwd
   :id: DESIGN_6896092080e7
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      This is the function to forward SE and CP for the tasks configured in Adapter

   .. image:: ./img/rba_WdgSConfAdapt_WdgMSupervisedEntity_Fwd_dSD_GUID_c65b73fb-790a-41c5-8c9e-d81893c8b3f7.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMSupervisedEntity\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMSupervisedEntity\_Fwd\(Autosar arg1\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968


.. design:: rba_WdgSConfAdapt_WdgMVariable_Forward
   :id: DESIGN_db9620e0cb61
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
   

   .. image:: ./img/rba_WdgSConfAdapt_WdgMVariable_Forward_dSD_GUID_3465f676-8483-4dfc-9942-64df23cd7c09.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgMVariable\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgMVariable\_Forward\(Autosar arg1\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968


.. design:: rba_WdgSConfAdapt_WdgM_CreateWdgMTrigger_Fwd
   :id: DESIGN_1438bc282c68
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      Function to decide on creation of WdgMTriggers based on the Cpu type configured

   .. image:: ./img/rba_WdgSConfAdapt_WdgM_CreateWdgMTrigger_Fwd_dSD_GUID_06caa802-7350-469f-aa91-fbff7b4929db.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgM\_CreateWdgMTrigger\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgM\_CreateWdgMTrigger\_Fwd\(Autosar arg1, int index, String cputype, WdgMMode mode, WdgMConfigSet shortname\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968

.. design:: rba_WdgSConfAdapt_WdgM_CreateWdgMWatchdog_Fwd
   :id: DESIGN_d7bd2e72135b
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      Function to decide on creation of WdgMWatchdogs based on the Cpu type configured

   .. image:: ./img/rba_WdgSConfAdapt_WdgM_CreateWdgMWatchdog_Fwd_dSD_GUID_d5fce986-6d1b-4af1-917d-cd71d9d9f23a.jpg
      :width: 400px

   *ActivityOfSubactivity_30*

   .. image:: ./img/ActivityOfSubactivity_30_GUID_53e0e07f-f0f6-4883-bf2f-60bce50bfdb2.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgM\_CreateWdgMWatchdog\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgM\_CreateWdgMWatchdog\_Fwd\(\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3687,PS\-681a0\_3900,PS\-681a0\_3689,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3700,PS\-681a0\_3701,PS\-681a0\_3702,PS\-681a0\_3703,PS\-681a0\_3704,PS\-681a0\_3873,PS\-681a0\_3719,PS\-681a0\_3722,PS\-681a0\_3854,PS\-681a0\_3968

.. design:: rba_WdgSConfAdapt_WdgM_Forward
   :id: DESIGN_83fc5a422791
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_84ea063c507c, SWREQ_1d9d50a5444e, SWREQ_0038994d213a, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_11e09595f131, SWREQ_d5c8e18134eb, SWREQ_f23abca8dae0, SWREQ_1836a42ddf92, SWREQ_5d4fddab6fb6, SWREQ_b2f7f13b1063, SWREQ_21a02fe8389b, SWREQ_4984d5d64fb3, SWREQ_44ccbb232918, SWREQ_fbc3659666bd

   *Description:*
      This is the main function for forwarding called from rba\_WdgSConfAdapt\_WdgM\_Forward.oaw.

   .. image:: ./img/rba_WdgSConfAdapt_WdgM_Forward_dSD_GUID_fa21353c-95db-4cc8-a505-4ee0bd7ccf16.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_WdgM\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_WdgM\_Forward\(Autosar arg1\)
         * allocates : 


=============================
rba_WdgSConfAdapt_Wdg_Forward
=============================

.. design:: CreateWdgConfig
   :id: DESIGN_735aea193d80
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e

   *Description:*
      Function to Create the wdg config set

   .. image:: ./img/CreateWdgConfig_dSD_GUID_414d4a30-ec9e-4104-94c9-53b1297f0bfe.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : CreateWdgConfig\_dSD
         * operation :  CreateWdgConfig\(Autosar arg1, String GeneralShortname, String WdgShortname, String ServiceType, String TriggerLoc, int WdgIndex\)
         * allocates : 

.. design:: CreateWdgConfigSets
   :id: DESIGN_31e37052c19c
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e

   *Description:*
      Function to create the Wdg Settings Config container

   .. image:: ./img/CreateWdgConfigSets_dSD_GUID_f2bb6bfb-f6c5-46a4-bde5-3f9b7204d7c7.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : CreateWdgConfigSets\_dSD
         * operation :  CreateWdgConfigSets\(Autosar arg1, String WdgCfgShrtName, String WdgShortName\)
         * allocates : 

.. design:: CreateWdgGeneral
   :id: DESIGN_2f45cff1031c
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e

   *Description:*
      Function to create the General container

   .. image:: ./img/CreateWdgGeneral_dSD_GUID_4d3024a5-bc37-493f-9a74-d3d86ef11b81.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : CreateWdgGeneral\_dSD
         * operation :  CreateWdgGeneral\(Autosar arg1, String GeneralShortname, String ServiceType, String TriggerLoc, int WdgIndex\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3683,PS\-681a0\_3684,PS\-681a0\_3685,PS\-681a0\_3686,PS\-681a0\_3900

.. design:: CreateWdgPublishedInfo
   :id: DESIGN_31ca75c03d6b
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e

   *Description:*
      Function to create the published information container

   .. image:: ./img/CreateWdgPublishedInfo_dSD_GUID_e2d4f62b-e320-45e8-b60e-90825fb18a6e.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : CreateWdgPublishedInfo\_dSD
         * operation :  CreateWdgPublishedInfo\(Autosar arg1, String WdgShortname\)
         * allocates : 

.. design:: CreateWdgSettingFast
   :id: DESIGN_dc921cd35e7d
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e

   *Description:*
      Function to create the fast mode settings container

   .. image:: ./img/CreateWdgSettingFast_dSD_GUID_acfd84e7-505b-422e-afc3-13f30ce37a13.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : CreateWdgSettingFast\_dSD
         * operation :  CreateWdgSettingFast\(Autosar arg1, String WdgCfgShrtName, String WdgShortName\)
         * allocates : 

.. design:: CreateWdgSettingOff
   :id: DESIGN_39b7d5189992
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e

   *Description:*
      Function to create the off mode settings container

   .. image:: ./img/CreateWdgSettingOff_dSD_GUID_27eead4e-2866-4e59-802a-dcad2dfc3a25.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : CreateWdgSettingOff\_dSD
         * operation :  CreateWdgSettingOff\(Autosar arg1, String WdgCfgShrtName, String WdgShortName\)
         * allocates : 

.. design:: CreateWdgSettingSlow
   :id: DESIGN_162ef5eb6674
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e

   *Description:*
      Function to create the slow mode settings container

   .. image:: ./img/CreateWdgSettingSlow_dSD_GUID_d64a504e-a1fb-44d6-8f4a-aa39fad24069.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : CreateWdgSettingSlow\_dSD
         * operation :  CreateWdgSettingSlow\(Autosar arg1, String WdgCfgShrtName, String WdgShortName\)
         * allocates : 


.. design:: rba_WdgSConfAdapt_Wdg_CreateWdgDevice
   :id: DESIGN_577956a04a3e
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e

   *Description:*
      Function to decide to create the different Wdg config set based on the device type configured

   .. image:: ./img/rba_WdgSConfAdapt_Wdg_CreateWdgDevice_dSD_GUID_2c6422cc-f90a-41f5-a32e-2a04628a2d61.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_Wdg\_CreateWdgDevice\_dSD
         * operation :  rba\_WdgSConfAdapt\_Wdg\_CreateWdgDevice\(Autosar arg1, int index, String DeviceType\)
         * allocates : PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3683,PS\-681a0\_3684,PS\-681a0\_3685,PS\-681a0\_3686,PS\-681a0\_3900

.. design:: rba_WdgSConfAdapt_Wdg_Forward
   :id: DESIGN_7dc160429f21
   :design_level: unit
   :allocates: SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_b7a141d212f8, SWREQ_6e38010b30b1, SWREQ_ecd1d161058f, SWREQ_bd1a0b1d52b1, SWREQ_1d9d50a5444e

   *Description:*
      This the main method for forwarding called from rba\_WdgSConfAdapt\_Wdg\_Forward.oaw

   .. image:: ./img/rba_WdgSConfAdapt_Wdg_Forward_dSD_GUID_6dde3ea7-15e8-4f4f-9c1c-c93b7cee0fc0.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_Wdg\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_Wdg\_Forward\(Autosar arg1\)
         * allocates : 


====================================
rba_WdgSConfAdapt_rba_WdgAlv_Forward
====================================

.. design:: rba_WdgSConfAdapt_createRba_WdgAlv
   :id: DESIGN_3d407d5c7ba6
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_f5b953e40439, SWREQ_f39f9a46fb6e, SWREQ_1b3482825aaa, SWREQ_fe046d592631, SWREQ_9e1cd3705238

   *Description:*
      Create only rba\_WdgAlv container

   .. image:: ./img/rba_WdgSConfAdapt_createRba_WdgAlv_dSD_GUID_59eb7b9d-800e-4cc6-8284-8ae96d2150a5.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_createRba\_WdgAlv\_dSD
         * operation :  rba\_WdgSConfAdapt\_createRba\_WdgAlv\(Autosar arg1\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_createRba_WdgAlv_General
   :id: DESIGN_9f3df0c4733c
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_f5b953e40439, SWREQ_f39f9a46fb6e, SWREQ_1b3482825aaa, SWREQ_fe046d592631, SWREQ_9e1cd3705238

   *Description:*
      Create rba\_WdgAlv\_General container with static value

   .. image:: ./img/rba_WdgSConfAdapt_createRba_WdgAlv_General_dSD_GUID_d2ec350c-7288-4311-be8a-eba11db57fa3.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_createRba\_WdgAlv\_General\_dSD
         * operation :  rba\_WdgSConfAdapt\_createRba\_WdgAlv\_General\(Autosar arg1\)
         * allocates : PS\-681a0\_3979,PS\-681a0\_3981,PS\-681a0\_4001,PS\-681a0\_4013,PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3900,PS\-681a0\_3993,PS\-681a0\_3963,PS\-681a0\_3962,PS\-681a0\_3996,PS\-681a0\_3967,PS\-681a0\_3727

.. design:: rba_WdgSConfAdapt_createRba_WdgAlv_TaskMonitoring
   :id: DESIGN_ee474e041c3d
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_f5b953e40439, SWREQ_f39f9a46fb6e, SWREQ_1b3482825aaa, SWREQ_fe046d592631, SWREQ_9e1cd3705238

   *Description:*
      Create rba\_WdgAlive  Monitoring Task container with user defined argumentsString containerName \- Short Name of the rba\_WdgDeadline Task Monitoring container,String seName \- Name of the WdgM Supervised entity to match for selecting a Checkpoint Reference,String checkpointName \-  Name of WdgM checkpoint to match for Checkpoint Reference,Real taskPeriod \- The task period value to be assigned

   .. image:: ./img/rba_WdgSConfAdapt_createRba_WdgAlv_TaskMonitoring_dSD_GUID_521904a4-bad6-4314-ba18-e55a078bea98.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_createRba\_WdgAlv\_TaskMonitoring\_dSD
         * operation :  rba\_WdgSConfAdapt\_createRba\_WdgAlv\_TaskMonitoring\(Autosar arg1, String ContainerName, String SeName, String checkpointName, Real taskPeriod\)
         * allocates : PS\-681a0\_3979,PS\-681a0\_3981,PS\-681a0\_4001,PS\-681a0\_4013,PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3900,PS\-681a0\_3993,PS\-681a0\_3963,PS\-681a0\_3962,PS\-681a0\_3996,PS\-681a0\_3967,PS\-681a0\_3727

.. design:: rba_WdgSConfAdapt_rba_WdgAlv_General_Forward
   :id: DESIGN_41e809bb23e3
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_f5b953e40439, SWREQ_f39f9a46fb6e, SWREQ_1b3482825aaa, SWREQ_fe046d592631, SWREQ_9e1cd3705238

   *Description:*
      This is the main function for forwarding General configuration to rba\_WdgAlv

   .. image:: ./img/rba_WdgSConfAdapt_rba_WdgAlv_General_Forward_dSD_GUID_edffb085-0831-478c-b241-bfeb9ff256a4.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_rba\_WdgAlv\_General\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_rba\_WdgAlv\_General\_Forward\(Autosar arg1\)
         * allocates : PS\-681a0\_3979,PS\-681a0\_3981,PS\-681a0\_4001,PS\-681a0\_4013,PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3900,PS\-681a0\_3993,PS\-681a0\_3963,PS\-681a0\_3962,PS\-681a0\_3996,PS\-681a0\_3967,PS\-681a0\_3727

.. design:: rba_WdgSConfAdapt_rba_WdgAlv_TaskContainer_Forward
   :id: DESIGN_a286d347270d
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_f5b953e40439, SWREQ_f39f9a46fb6e, SWREQ_1b3482825aaa, SWREQ_fe046d592631, SWREQ_9e1cd3705238

   *Description:*
      Read the configurations from rba\_WdgSConfAdapt and forward Task monitoring containers to rba\_WdgAlv

   .. image:: ./img/rba_WdgSConfAdapt_rba_WdgAlv_TaskContainer_Forward_dSD_GUID_60e3600b-8d08-4157-abc5-201a9f10c020.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_rba\_WdgAlv\_TaskContainer\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_rba\_WdgAlv\_TaskContainer\_Forward\(Autosar arg1\)
         * allocates : PS\-681a0\_3979,PS\-681a0\_3981,PS\-681a0\_4001,PS\-681a0\_4013,PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3900,PS\-681a0\_3993,PS\-681a0\_3963,PS\-681a0\_3962,PS\-681a0\_3996,PS\-681a0\_3967,PS\-681a0\_3727


=========================================
rba_WdgSConfAdapt_rba_WdgDeadline_Forward
=========================================

.. design:: rba_WdgSConfAdapt_createRba_WdgDeadline
   :id: DESIGN_d0e29c45461a
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_3ed7874323b5, SWREQ_b802867ac4e0, SWREQ_96afb8b82d17, SWREQ_135070e12caf, SWREQ_231c0d60cb18, SWREQ_86a92de84d98, SWREQ_9e1cd3705238

   *Description:*
      Create only rba\_WdgDeadline container

   .. image:: ./img/rba_WdgSConfAdapt_createRba_WdgDeadline_dSD_GUID_0805b60e-7f40-4261-9633-849f4d3bd760.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_createRba\_WdgDeadline\_dSD
         * operation :  rba\_WdgSConfAdapt\_createRba\_WdgDeadline\(\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_createRba_WdgDeadlineBswPartition
   :id: DESIGN_901e7545a2ba
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_3ed7874323b5, SWREQ_b802867ac4e0, SWREQ_96afb8b82d17, SWREQ_135070e12caf, SWREQ_231c0d60cb18, SWREQ_86a92de84d98, SWREQ_9e1cd3705238

   *Description:*
      Create rba\_WdgDeadline BswPartition container

   .. image:: ./img/rba_WdgSConfAdapt_createRba_WdgDeadlineBswPartition_dSD_GUID_ce1f0d58-0e8c-4e3f-aadf-76f1650cd95b.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_createRba\_WdgDeadlineBswPartition\_dSD
         * operation :  rba\_WdgSConfAdapt\_createRba\_WdgDeadlineBswPartition\(\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_createRba_WdgDeadlineConfigurationSet
   :id: DESIGN_6193a301192e
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_3ed7874323b5, SWREQ_b802867ac4e0, SWREQ_96afb8b82d17, SWREQ_135070e12caf, SWREQ_231c0d60cb18, SWREQ_86a92de84d98, SWREQ_9e1cd3705238

   *Description:*
      Create rba\_WdgDeadline Configuration Set container

   .. image:: ./img/rba_WdgSConfAdapt_createRba_WdgDeadlineConfigurationSet_dSD_GUID_db8410b0-576b-4503-a6d8-7a11ea487a4e.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_createRba\_WdgDeadlineConfigurationSet\_dSD
         * operation :  rba\_WdgSConfAdapt\_createRba\_WdgDeadlineConfigurationSet\(\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_createRba_WdgDeadlineGeneral
   :id: DESIGN_5ac7e8324189
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_3ed7874323b5, SWREQ_b802867ac4e0, SWREQ_96afb8b82d17, SWREQ_135070e12caf, SWREQ_231c0d60cb18, SWREQ_86a92de84d98, SWREQ_9e1cd3705238

   *Description:*
      Create rba\_WdgDeadlineGeneral container with static value

   .. image:: ./img/rba_WdgSConfAdapt_createRba_WdgDeadlineGeneral_dSD_GUID_cce2d231-661f-4fd3-8dcc-271379a668bf.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_createRba\_WdgDeadlineGeneral\_dSD
         * operation :  rba\_WdgSConfAdapt\_createRba\_WdgDeadlineGeneral\(Autosar arg1\)
         * allocates : PS\-681a0\_3979,PS\-681a0\_3981,PS\-681a0\_4001,PS\-681a0\_4013,PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3900,PS\-681a0\_3993,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3870,PS\-681a0\_3696,PS\-681a0\_3697,PS\-681a0\_3698,PS\-681a0\_3699,PS\-681a0\_3872,PS\-681a0\_3727

.. design:: rba_WdgSConfAdapt_createRba_WdgDeadlineTaskMonitoring
   :id: DESIGN_2b5727191a3b
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_3ed7874323b5, SWREQ_b802867ac4e0, SWREQ_96afb8b82d17, SWREQ_135070e12caf, SWREQ_231c0d60cb18, SWREQ_86a92de84d98, SWREQ_9e1cd3705238

   *Description:*
      Create rba\_WdgDeadline  Monitoring Task container with user defined argumentsString containerName \- Short Name of the rba\_WdgDeadline Task Monitoring container,String seName \- Name of the WdgM Supervised entity to match for selecting a Checkpoint Reference,String checkpointName \-  Name of WdgM checkpoint to match for Checkpoint Reference,Real taskPeriod \- The task period value to be assigned

   .. image:: ./img/rba_WdgSConfAdapt_createRba_WdgDeadlineTaskMonitoring_dSD_GUID_6cc41d6f-8641-46ea-847b-e30e0c6988a9.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_createRba\_WdgDeadlineTaskMonitoring\_dSD
         * operation :  rba\_WdgSConfAdapt\_createRba\_WdgDeadlineTaskMonitoring\(Autosar arg1, String containerName, String seName, String checkpointName, Real taskPeriod\)
         * allocates : 


.. design:: rba_WdgSConfAdapt_rba_WdgDeadlineConfigurationSetVariable_Fwd
   :id: DESIGN_78f0fa391161
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_3ed7874323b5, SWREQ_b802867ac4e0, SWREQ_96afb8b82d17, SWREQ_135070e12caf, SWREQ_231c0d60cb18, SWREQ_86a92de84d98, SWREQ_9e1cd3705238

   *Description:*
      Forward variable values to \"rba\_WdgDeadlineConfigSet\"

   .. image:: ./img/rba_WdgSConfAdapt_rba_WdgDeadlineConfigurationSetVariable_Fwd_dSD_GUID_60e5ab4d-8775-4ec0-933a-b57b3613d554.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_rba\_WdgDeadlineConfigurationSetVariable\_Fwd\_dSD
         * operation :  rba\_WdgSConfAdapt\_rba\_WdgDeadlineConfigurationSetVariable\_Fwd\(Autosar arg1\)
         * allocates : PS\-681a0\_3979,PS\-681a0\_3981,PS\-681a0\_4001,PS\-681a0\_4013,PS\-681a0\_3672,PS\-681a0\_3673,PS\-681a0\_3674,PS\-681a0\_3675,PS\-681a0\_3900,PS\-681a0\_3993,PS\-681a0\_3965,PS\-681a0\_3964,PS\-681a0\_3870,PS\-681a0\_3696,PS\-681a0\_3697,PS\-681a0\_3698,PS\-681a0\_3699,PS\-681a0\_3872,PS\-681a0\_3727


.. design:: rba_WdgSConfAdapt_rba_WdgDeadline_Forward
   :id: DESIGN_610f87328435
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_3ed7874323b5, SWREQ_b802867ac4e0, SWREQ_96afb8b82d17, SWREQ_135070e12caf, SWREQ_231c0d60cb18, SWREQ_86a92de84d98, SWREQ_9e1cd3705238

   *Description:*
      This is the main function for forwarding configuration to rba\_WdgDeadline

   .. image:: ./img/rba_WdgSConfAdapt_rba_WdgDeadline_Forward_dSD_GUID_e9215cac-670b-40f9-98f9-6cb109781116.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_rba\_WdgDeadline\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_rba\_WdgDeadline\_Forward\(Autosar arg1\)
         * allocates : 

.. design:: rba_WdgSConfAdapt_rba_WdgDeadline_VariableConfig_Forward
   :id: DESIGN_f1899bff3044
   :design_level: unit
   :allocates: SWREQ_96f8ee2ba060, SWREQ_20d6f8a369fc, SWREQ_75c7cd9eee2b, SWREQ_5b481c891a0c, SWREQ_efe5d956f28a, SWREQ_63a2d21ca875, SWREQ_1d9d50a5444e, SWREQ_1bd8ea4f15fa, SWREQ_9ef14ec47349, SWREQ_fa29b8070ee9, SWREQ_3ed7874323b5, SWREQ_b802867ac4e0, SWREQ_96afb8b82d17, SWREQ_135070e12caf, SWREQ_231c0d60cb18, SWREQ_86a92de84d98, SWREQ_9e1cd3705238

   *Description:*
      Read configufuration from rba\_WdgSConfAdapt and forward value to rba\_WdgDeadline

   .. image:: ./img/rba_WdgSConfAdapt_rba_WdgDeadline_VariableConfig_Forward_dSD_GUID_d224a456-9dd7-4be0-8c5f-63264c974b85.jpg
      :width: 400px


   .. admonition:: Migration

      .. hlist::

         * dSD : rba\_WdgSConfAdapt\_rba\_WdgDeadline\_VariableConfig\_Forward\_dSD
         * operation :  rba\_WdgSConfAdapt\_rba\_WdgDeadline\_VariableConfig\_Forward\(Autosar arg1\)
         * allocates : 


