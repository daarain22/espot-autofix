***********************************
Software Requirements Specification
***********************************

###########################
Requirements Overview Table
###########################

.. needtable::
   :types: sw_requirement
   :filter: docname == "rba_WdgSConfAdapt/docs/src/rqrm/requirements"
   :style: table
   :columns: id, title as "Requirement", safety_classification


#####################
Detailed Requirements
#####################

.. needextend:: type == "sw_requirement" and docname == "rba_WdgSConfAdapt/docs/src/rqrm/requirements"
   :+specifies: SWARCH_1be6be6e5f05


======================
FC "rba_WdgSConfAdapt"
======================

.. info::


   The module “rba_WdgSConfAdapt” is an adapter to ease configuration of AUTOSAR Watchdog functionality for PL - DGS.

.. info::


   It provides a configuration encapsulation over the following modules responsible for watchdog functionality:

   a. AUTOSAR Modules:

   1. WdgM

   2. WdgIf

   3. Wdg

   b. Non-AUTOSAR Modules:

   1. rba_WdgDeadline

   2. rba_WdgAlv

--------------------------
Acronyms and abbreviations
--------------------------

.. info::


   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | **Abbreviation/Acronym**                        | **Description**                                                                                                |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | DEM                                             | Diagnostic Event Manager                                                                                       |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | DET                                             | Development Error Tracer                                                                                       |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | DGS                                             | Diesel Gasoline System                                                                                         |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Wdg                                             | Watchdog Driver                                                                                                |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | WdgIf                                           | Watchdog Interface                                                                                             |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | WdgM                                            | Watchdog Manager                                                                                               |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | rba_WdgDeadline                                 | Legacy (MEDC17) deadline monitoring in MDG1                                                                    |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | rba_WdgAlv                                      | Alive monitoring                                                                                               |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | PAC                                             | Package                                                                                                        |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | COMP                                            | Component                                                                                                      |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Mcal                                            | Micro-controller Abstraction Layer                                                                             |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | PL-DGS                                          | Product Line Diesel Gasoline System                                                                            |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Stabi IC                                        | Voltage Stabiliser Integrated Circuit                                                                          |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | IFX                                             | Infineon Device                                                                                                |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | JDP                                             | Joint Development Project device                                                                               |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | MDG1                                            | Motor management Diesel Gasoline 1(first ECU generation which is designed as platform for diesel and gasoline) |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | ISR                                             | Interrupt Service Routine                                                                                      |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | GTM                                             | Generic Timer Module                                                                                           |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | AUTOSAR                                         | AUtomotive Open System ARchitecture                                                                            |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | MEDC17                                          | Motronic Electronic Diesel Control                                                                             |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | SyC                                             | System Control                                                                                                 |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | BswM                                            | Base software mode Manager                                                                                     |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | MCC                                             | Multiple Configuration Container                                                                               |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | PBVC                                            | PostBuild Variant Criterion                                                                                    |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | Os                                              | AUTOSAR Operating system                                                                                       |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+
   | BC                                              | Base Component                                                                                                 |
   +-------------------------------------------------+----------------------------------------------------------------------------------------------------------------+

-----
Terms
-----

.. info::


   +----------------------+-------------------------------------------------------------+
   | ***Term***           | ***Refers to***                                             |
   +----------------------+-------------------------------------------------------------+
   | Adapter              | Module “rba_WdgSConfAdapt”                                  |
   +----------------------+-------------------------------------------------------------+
   | Encapsulated modules | Cluster of WdgM, WdgIf, Wdg, rba_WdgAlv and rba_WdgDeadline |
   +----------------------+-------------------------------------------------------------+
   | Peripheral Core      | CPU0 (for IFX) / CPU2 (for JDP/ST)                          |
   +----------------------+-------------------------------------------------------------+
   | Locked Core          | CPU1 (for IFX) / CPU0 (for JDP/ST)                          |
   +----------------------+-------------------------------------------------------------+
   | Performance Core     | CPU2 (for IFX) / CPU1 (for JDP/ST)                          |
   +----------------------+-------------------------------------------------------------+
   | Core 3               | CPU3 (for IFX only)                                         |
   +----------------------+-------------------------------------------------------------+
   | Core 4               | CPU4 (for IFX only)                                         |
   +----------------------+-------------------------------------------------------------+
   | Core 5               | CPU5 (for IFX only)                                         |
   +----------------------+-------------------------------------------------------------+
   | Core 00              | CL0-CPU0 (ST_UCU_DEV5)                                      |
   +----------------------+-------------------------------------------------------------+
   | Core 01              | CL0-CPU1 (ST_UCU_DEV5)                                      |
   +----------------------+-------------------------------------------------------------+
   | Core 10              | CL1-CPU0 (ST_UCU_DEV5)                                      |
   +----------------------+-------------------------------------------------------------+
   | Core 11              | CL1-CPU1 (ST_UCU_DEV5)                                      |
   +----------------------+-------------------------------------------------------------+
   | Core 20              | CL2-CPU0 (ST_UCU_DEV5)                                      |
   +----------------------+-------------------------------------------------------------+
   | Core 21              | CL2-CPU1 (ST_UCU_DEV5)                                      |
   +----------------------+-------------------------------------------------------------+


-----------------------------
Dependencies to other modules
-----------------------------

.. info::


   1.The adapter module configures the modules WdgM, WdgIf, Wdg, rba_WdgAlv & rba_WdgDeadline. Hence, these modules should be available and its dependencies should be taken care.

.. info::


   2.The encapsulated modules should be compliant to AUTOSAR 4.2.2

.. info::


   3.MCU: Used to identify the supported machine family (Ex: IFX, JDP or ST).

.. info::


   4. Os: Used to read the number of cores controlled by Os.

-----------
Constraints
-----------

.. info::


   ∙The scope of the adapter is to provide limited configuration parameters to configure the watchdog functionality for PL-DGS.

.. info::


   ∙The adapter forwards configuration of encapsulated modules for IFX, JDP and ST controllers.

-----------
Assumptions
-----------

.. info::


   ∙The adapter will only forward configuration to the encapsulated modules, the dependent modules of the encapsulated modules will not be configured by the adapter.

.. info::


   ∙Configuration of GTM, for Wdg usage in ISR mode, is not in the scope of the adapter. This has to be handled by the integrator.

.. info::


   ∙No configuration required in BswM related to WdgM mode change.

====================================
Variant Definition and Configuration
====================================

.. info::

      The component does not support software variants using system constants.


============
Requirements
============

-------------------
General Requirement
-------------------

.. info::


   **The operational overview of the adapter is as shown below:**

   |BSW_SWS_WDGS_rba_WdgSConfAdapt_RBA_O3800_0_inline.png|

   .. |BSW_SWS_WDGS_rba_WdgSConfAdapt_RBA_O3800_0_inline.png| image:: ./resources/BSW_SWS_WDGS_rba_WdgSConfAdapt_RBA_O3800_0_inline.png
      :width: 400px

.. sw_requirement::
   :id: SWREQ_dd0841b713e9
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The adapter shall configure the mandatory and optional parameters of the encapsulated modules via internal scripts based on design decisions and user inputs.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631742,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3628
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the generated files of encapsulated modules

.. info::


   The modules impacted by "rba_WdgSConfAdapt" are as shown below:

   |BSW_SWS_WDGS_rba_WdgSConfAdapt_RBA_O3629_1_inline.png|

   | 


   .. |BSW_SWS_WDGS_rba_WdgSConfAdapt_RBA_O3629_1_inline.png| image:: ./resources/BSW_SWS_WDGS_rba_WdgSConfAdapt_RBA_O3629_1_inline.png
      :width: 400px

.. sw_requirement::
   :id: SWREQ_96f8ee2ba060
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Both Deadline and Alive monitoring shall not be supported for the same task

   .. admonition:: Migration

      .. hlist::

         * creator : DCK5KOR
         * CRQ : RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3979
         * subtype : Functional requirement

   .. verification_criteria::

      Ensure that the Validation action of Adapter reports an error

.. sw_requirement::
   :id: SWREQ_20d6f8a369fc
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Deadline and/or Alive monitoring shall be supported irrespective of the schedule period of WdgM_MainFunction().

   .. admonition:: Migration

      .. hlist::

         * creator : DCK5KOR
         * CRQ : RQONE01079861,RQONE01211792,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3981
         * subtype : Functional requirement

   .. verification_criteria::

      Ensure that the Validation action of Adapter doesn't report any error if Deadline/Alive monitoring is configured for any value of the periodicity of WdgM_MainFunction()

----------------------
Functional Requirement
----------------------

.. info::


   The adapter should provide the following functionality.

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Development Error Tracer (DET)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_75c7cd9eee2b
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Encapsulate the configuration of DET for the modules WdgM, WdgIf, Wdg, rba_WdgAlv and rba_WdgDeadline as a single configuration parameter inside rba_WdgSConfAdapt.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631735, CSCRM00631742, CSCRM00631732, CSCRM00631730, RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3672
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the generated macros of the encapsulated  modules

.. sw_requirement::
   :id: SWREQ_5b481c891a0c
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Provide a flexibility to enable or disable Development error detection and reporting for encapsulated modules.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631742, CSCRM00631732, CSCRM00631730, CSCRM00636040, RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3673
         * subtype : Functional requirement

   .. verification_criteria::

      If DET is enabled, the generated macros should be set to "STD_ON", else the generated macros should be set to "STD_OFF"

.. sw_requirement::
   :id: SWREQ_efe5d956f28a
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   If DET configuration in the adapter is enabled, the adapter will activate the DET functionality in the encapsulated modules WdgM, WdgIf, Wdg, rba_WdgAlv and rba_WdgDeadline.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631735, CSCRM00631742, CSCRM00631732, CSCRM00631730, RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3674
         * subtype : Functional requirement

   .. verification_criteria::

      If DET is enabled, the generated macros should be set to "STD_ON" for all the encapsulated modules

.. sw_requirement::
   :id: SWREQ_63a2d21ca875
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   If DET configuration is disabled in the adapter, the DET functionality inside the encapsulated modules should be deactivated.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631735, CSCRM00631742, CSCRM00631732, CSCRM00631730, RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3675
         * subtype : Functional requirement

   .. verification_criteria::

      If DET is disabled, the generated macros should be set to "STD_OFF" for all the encapsulated modules


~~~~~~~~~~~~~~~~~~
Internal Watchdog 
~~~~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_b7a141d212f8
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Provision to configure initial timeout of internal watchdog (Wdg).

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631742,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3683
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the forwarded values to WdgIf

.. sw_requirement::
   :id: SWREQ_6e38010b30b1
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The timeout value will be common to all the configured internal watchdogs.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631742,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3684
         * subtype : Functional requirement

   .. verification_criteria::

      Configure the tag and verify the values forwarded to all internal Wdg drivers

.. sw_requirement::
   :id: SWREQ_ecd1d161058f
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The unit of time entered will be seconds.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631742,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3685
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the value forwarded to Wdg drivers are in seconds

.. sw_requirement::
   :id: SWREQ_bd1a0b1d52b1
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The range will be 0.0 sec to 10.7sec.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631742, CSCRM00636040,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3686
         * subtype : Functional requirement

   .. verification_criteria::

      Check the BCT error if the value configured is out of range. Verify the value forwarded if the configured value is within the range

.. sw_requirement::
   :id: SWREQ_84ea063c507c
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Only the internal watchdogs which have to be triggered by WdgM should be configured in adapter.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00714093,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3687
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether all the internal watchdogs are forwarded to WdgM and WdgIf

.. sw_requirement::
   :id: SWREQ_1d9d50a5444e
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Enable internal watchdogs based on the number of cores controlled by Os.

   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------+---------------------------------------------------+
   | **Machine family**                   | **IFX – internal watchdog to enable**                                                                                    | **JDP/ST – internal watchdog to enable**                    | **ST DEV5 – internal watchdog to enable**         |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------+---------------------------------------------------+
   | **number of cores controlled by Os** |                                                                                                                          |                                                             |                                                   |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------+---------------------------------------------------+
   | 1                                    | Peripheral core Wdg & Peripheral core safety Wdg                                                                         | Peripheral core Wdg                                         | Cl0_Core0_Swt1                                    |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------+---------------------------------------------------+
   | 2                                    | Peripheral core Wdg, Peripheral core safety Wdg & Locked core Wdg                                                        | Peripheral core Wdg & Locked core Wdg                       | Cl0_Core1_Swt1                                    |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------+---------------------------------------------------+
   | 3                                    | Peripheral core Wdg, Peripheral core safety Wdg, Locked core Wdg & Performance core Wdg                                  | Peripheral core Wdg, Locked core Wdg & Performance core Wdg | Cl1_Core0_Swt1                                    |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------+---------------------------------------------------+
   | 4                                    | Peripheral core Wdg, Peripheral core safety Wdg, Locked core Wdg, Performance core Wdg & Core3 Wdg                       | Not supported                                               | Cl1_Core1_Swt1                                    |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------+---------------------------------------------------+
   | 5                                    | Peripheral core Wdg, Peripheral core safety Wdg, Locked core Wdg, Performance core Wdg, Core3 Wdg & Core4 Wdg            | Not supported                                               | Cl2_Core0_Swt1                                    |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------+---------------------------------------------------+
   | 6                                    | Peripheral core Wdg, Peripheral core safety Wdg, Locked core Wdg, Performance core Wdg, Core3 Wdg, Core4 Wdg & Core5 Wdg | Not supported                                               | Cl2_Core1_Swt1                                    |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------+-------------------------------------------------------------+---------------------------------------------------+


   Information: JDP/ST Machine types are currently available with a maximum core of three. For ST DEV 5 supports maximum core of six.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : RQONE00734587, RQONE00760585,RQONE01831430,RQONE01812143, RQONE01688534,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3900
         * subtype : Functional requirement

   .. verification_criteria::

      Configure different values for OsNumCores in OS and verify the appropriate internal watchdogs forwarded. Check if the validation error is reported for wrong configuration

.. sw_requirement::
   :id: SWREQ_0038994d213a
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The internal watchdog can be serviced by ISR or scheduled function. A provision to select between ISR and scheduled function should be made available in the adapter.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631742, CSCRM00636040,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3689
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the macro generated based on the service type configured

.. info::
   When scheduled function is selected, the watchdog service function should be scheduled in 10ms task raster.

.. info::


   If ISR option is selected, the GTM module will be configured for 10ms timeout ISR which will service the watchdog.

~~~~~~~~~~
Monitoring
~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_1bd8ea4f15fa
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Perform Deadline or Alive monitoring on all the three tasks (i.e. 1ms, 10ms and Background Task) of Base Software.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3993
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the error message is reported, if any of the three tasks is not configured. If all the three tasks are configured, verify the forwarded values to the encapsulated modules

^^^^^^^^^^^^^^^^
Alive Monitoring
^^^^^^^^^^^^^^^^

.. info::


   Alive monitoring should be supported for a multi-core system.

.. sw_requirement::
   :id: SWREQ_f5b953e40439
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Provide a provision to choose the monitoring period for a task. This is the time period over which the monitoring evaluation of the task will be performed.

   Allowed monitoring periods are:

   - 10ms

   - 20ms

   - 50ms

   - 100ms

   - 300ms

   | 


   .. admonition:: Migration

      .. hlist::

         * creator : DCK5KOR
         * CRQ : RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3963
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the calculated value of the expected Alive indications (forwarded by Adapter to WdgM)

.. sw_requirement::
   :id: SWREQ_9ef14ec47349
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Provide a provision to define the maximum number of occurrences of a task allowed in the monitoring period

   .. admonition:: Migration

      .. hlist::

         * creator : DCK5KOR
         * CRQ : RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3965
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the forwarded value of the Max margin to WdgM

.. sw_requirement::
   :id: SWREQ_fa29b8070ee9
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Provide a provision to define the minimum number of occurrences of a task allowed in the monitoring period

   .. admonition:: Migration

      .. hlist::

         * creator : DCK5KOR
         * CRQ : RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3964
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the forwarded value of the Min margin to WdgM

.. sw_requirement::
   :id: SWREQ_f39f9a46fb6e
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Provide a provision to define the number of allowed Alive monitoring failures for a task

   .. admonition:: Migration

      .. hlist::

         * creator : DCK5KOR
         * CRQ : RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3962
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the forwarded value of Failed Supervision Cycle tolerance to WdgM

.. sw_requirement::
   :id: SWREQ_1b3482825aaa
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The Adapter shall forward the configuration parameters of WdgM for Alive monitoring based on the user inputs provided in Adapter.

   .. admonition:: Migration

      .. hlist::

         * creator : DCK5KOR
         * CRQ : RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3996
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the Alive parameters forwarded under the ConfigSet of WdgM

.. sw_requirement::
   :id: SWREQ_fe046d592631
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Alive monitoring shall be supported only for an instance of 1ms, 10ms and Background tasks.

   .. admonition:: Migration

      .. hlist::

         * creator : DCK5KOR
         * CRQ : RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3967
         * subtype : Functional requirement

   .. verification_criteria::

      Check for the error reported if more than one instance of 1ms, 10ms and Bg tasks are configured

^^^^^^^^^^^^^^^^^^^
Deadline monitoring
^^^^^^^^^^^^^^^^^^^

.. info::


   Deadline monitoring similar to MEDC17 SyC, should be supported for a multi-core system.

.. sw_requirement::
   :id: SWREQ_3ed7874323b5
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Provide provision to perform Deadline monitoring of more Background tasks. Deadline monitoring of these additional tasks should be optional.

   .. admonition:: Migration

      .. hlist::

         * creator : epa2kor
         * CRQ : CSCRM00788008, RQONE00760585,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3870
         * subtype : Functional requirement

   .. verification_criteria::

      Based on the OsNumofCores, verify the error message for repeated instances of Bg task.Verify the forwarded values for additional Bg tasks configured

.. sw_requirement::
   :id: SWREQ_b802867ac4e0
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Maximum time limit for deadline monitoring should be similar to legacy MEDC17 behaviour.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631732,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3696
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the correct time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_96afb8b82d17
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙For 1ms Task – maximum limit will be 1.9ms

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631732,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3697
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the legacy time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_135070e12caf
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙For 10ms Task – maximum limit will be 19ms

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631732,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3698
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the legacy time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_231c0d60cb18
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙For Background Task – maximum limit will be 300ms

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631732,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3699
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the legacy time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_86a92de84d98
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙For additional Background Tasks – maximum limit will be 300ms

   .. admonition:: Migration

      .. hlist::

         * creator : epa2kor
         * CRQ : CSCRM00788008, RQONE00760585,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3872
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the legacy time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_11e09595f131
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The minimum timeout limit is 0sec for all the monitored tasks.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00788008,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3700
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the minimum time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_d5c8e18134eb
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   For test purpose, the maximum timeout limit can be extended by 50% of the legacy timeout limits. The new maximum timeout value when extended option is selected will be: Extended Max Limit = Legacy timeout duration + 50% of Legacy timeout duration.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00788008,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3701
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the correct time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_f23abca8dae0
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙For 1ms task – Extended timeout value will be 2.8ms

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631732,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3702
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the extended time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_1836a42ddf92
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙For 10ms task – Extended timeout value will be 28ms

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631732,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3703
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the extended time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_5d4fddab6fb6
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙For Background task – Extended timeout value will be 450ms

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631732,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3704
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the extended time limit is forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_b2f7f13b1063
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙For additional Background tasks – Extended timeout value will be 450ms

   .. admonition:: Migration

      .. hlist::

         * creator : epa2kor
         * CRQ : CSCRM00788008, RQONE00760585,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3873
         * subtype : Functional requirement

   .. verification_criteria::

      Verify whether the extended time limit is forwarded to WdgM

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Deadline and Alive monitoring evaluation and triggering internal watchdog
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. info::


   ∙The deadline monitoring evaluation and triggering of the internal watchdog should take place every 10msec. This implies that Watchdog Manager Main Function [WdgM_MainFunction()] which handles these should be scheduled in 10ms Task.

.. info::


   ∙The Alive monitoring evaluation and triggering of the internal watchdog should take place either every 10msec or 5msec. This implies that Watchdog Manager Main Function [WdgM_MainFunction()] which handles these should be scheduled either in 10ms Task or in 5ms task.

.. sw_requirement::
   :id: SWREQ_21a02fe8389b
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙The internal watchdog shall be active for 30ms after being serviced by WdgM on successful deadline monitoring.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631732; CSCRM00631745,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3719
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the timeout value at Fast mode forwarded to Wdg driver and Trigger condition forwarded to WdgM

.. sw_requirement::
   :id: SWREQ_d92b10dd2cb8
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   ∙Any monitoring failure should result in a watchdog reset (reset after internal watchdog timeout, no additional delay in reset). Microcontroller reset [Mcu_PerformReset()] should not be called.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631734,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3720
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the macro Immediate Reset is set to "STD_OFF" in WdgM

~~~~~~~~~
Debugging
~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_4984d5d64fb3
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   On monitoring failure, the debug information provided by WdgM should be available.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631734,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3722
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the macro for "Debug Option Enable" is set to "STD_ON" in WdgM

~~~~~~~~~~~~~
Miscellaneous
~~~~~~~~~~~~~

.. info::


   Additional Functional Requirements which impact design decisions.

.. sw_requirement::
   :id: SWREQ_9e1cd3705238
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   For the encapsulated modules, enable the existence of API that provides SW module version information.

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00631735, CSCRM00631745, CSCRM00631734, CSCRM00631730, RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3727
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the macro for "Version Information API" is set to "STD_ON" for all the encapsulated modules

.. sw_requirement::
   :id: SWREQ_44ccbb232918
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Disable the feature of error reporting to DEM for WdgM.

   .. admonition:: Migration

      .. hlist::

         * creator : mal6kor
         * CRQ : CSCRM00714093,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3854
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the macro for DEM feature is set to "STD_OFF" in WdgM

.. sw_requirement::
   :id: SWREQ_fbc3659666bd
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Provide a provision to select the task raster (as part of Adapter's configuration) in which the Main function of WdgM (WdgM_MainFunction()) is scheduled. Allowed values are 5ms & 10ms

   .. admonition:: Migration

      .. hlist::

         * creator : DCK5KOR
         * CRQ : CSCRM00714093, RQONE01079861,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-681a0\_3968
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the value of supervision cycle configured in WdgM

~~~~~~~~~~~~~~~~~~~~
Error classification
~~~~~~~~~~~~~~~~~~~~

.. info::


   The adapter does not have any error mechanism. This module only provides configuration to the encapsulated modules.

~~~~~~~~~~~~~~~
Error detection
~~~~~~~~~~~~~~~

.. info::


   The adapter does not have any error mechanism. This module only provides configuration to the encapsulated modules.

~~~~~~~~~~~~~~~~~~
Error notification
~~~~~~~~~~~~~~~~~~

.. info::


   The adapter does not have any error mechanism. This module only provides configuration to the encapsulated modules.

==========
Interfaces
==========

-----------------
API specification
-----------------

.. info::


   The adapter does not provide any API.

