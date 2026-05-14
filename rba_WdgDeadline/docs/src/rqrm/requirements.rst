***********************************
Software Requirements Specification
***********************************

###########################
Requirements Overview Table
###########################

.. needtable::
   :types: sw_requirement
   :filter: docname == "rba_WdgDeadline/docs/src/rqrm/requirements"
   :style: table
   :columns: id, title as "Requirement", safety_classification


#####################
Detailed Requirements
#####################

.. needextend:: type == "sw_requirement" and docname == "rba_WdgDeadline/docs/src/rqrm/requirements"
   :+specifies: SWARCH_8a72fe9c0a5c


====================
FC "rba_WdgDeadline"
====================

.. info::


   This specification specifies the functionality and the API requirements coming from the Legacy SYC module of Mx17 Deadline Monitoring.

--------------------------
Acronyms and abbreviations
--------------------------

.. info::


   |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2808_Word_Document.png|

   .. |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2808_Word_Document.png| image:: ./resources/BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2808_Word_Document.png
      :width: 400px

---------------------------
Constraints and assumptions
---------------------------

~~~~~~~~~~~
Limitations
~~~~~~~~~~~

.. info::


   Not Applicable

~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Applicability to car domains
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. info::


   Powertrain

-----------------------------
Dependencies to other modules
-----------------------------

.. info::


   **Watchdog Manager (WdgM)**

.. info::


   WdgM is a **mandatory** component to be used with rba_WdgDeadline. rba_WdgDeadline uses WdgM function 'WdgM_CheckpointReached' to report checkpoint for deadline monitoring. Based on this, WdgM calculates supervision status and takes necessary actions based on the the status.

.. info::

   **Development Error Tracer (Det)**


.. info::


   If development error detection is enabled, the rba_WdgDeadline informs Development Error Tracer about detected development errors.

~~~~~~~~~~~~~~
File structure
~~~~~~~~~~~~~~

^^^^^^^^^^^^^^^^^^^
Code file structure
^^^^^^^^^^^^^^^^^^^

.. info::


   **rba_WdgDeadline_Cfg.c:** This code file should have function 'rba_WdgDeadline_GetVersionInfo', 'rba_WdgDeadline_SetMode' and the APIs for reporting checkpoint for deadline monitoring of task containers configured under Base Software Partition.

^^^^^^^^^^^^^^^^^^^^^
Header file structure
^^^^^^^^^^^^^^^^^^^^^

.. info::


   The file include structure shall be as follows:

   | 


.. info::


   |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O3070_PowerPoint_Slide.png|

   .. |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O3070_PowerPoint_Slide.png| image:: ./resources/BSW_SWS_WDGS_rba_WdgDeadline_RBA_O3070_PowerPoint_Slide.png
      :width: 400px

====================================
Variant Definition and Configuration
====================================

.. info::


      The component does not support software variants using system constants

============
Requirements
============

.. info::


   The 'SYC_deadline' module in Mx17 monitors the deadlines of different tasks and also services the CPU watchdog. This functionality does not fit into the ECUM package in the Autosar architecture, it is more of user of the WdgS package. Out of these functionalities, the ones mentioned below belong to the SYC_deadline.

--------------------
Software Requirement
--------------------

~~~~~~~~~~~~~~~~~~
Legacy Requirement
~~~~~~~~~~~~~~~~~~

.. info::


   Perform the Deadline monitoring of the below task containers

.. sw_requirement::
   :id: SWREQ_b335198105b3
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Monitoring of 1ms container.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00436949,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3236
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the Local status and the corresponding running counter value of WdgM 

.. sw_requirement::
   :id: SWREQ_b911a01812af
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Monitoring of 10 ms container.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00436949,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3237
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the Local status and the corresponding running counter value of WdgM 

.. sw_requirement::
   :id: SWREQ_3463d6b8ee6a
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Monitoring of background container of 300ms duration maximum.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00436949,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3239
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the Local status and the corresponding running counter value of WdgM 

~~~~~~~~~~~~~~~~~~~~~
Multicore Requirement
~~~~~~~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_efedf6e0b91e
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Deadline monitoring shall be performed for BSW tasks.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00489212, RQONE01014269,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3242
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the Local status of Deadline tasks, Global status and running counter values of WdgM  

.. sw_requirement::
   :id: SWREQ_3498a1d1c3de
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   rba_WdgDeadline should set the Watchdog Manager Mode to activate Supervised Entity configured inside WdgM and Checkpoints corresponding to Task containers.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00489212,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3244
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the mode value before and after the start of OS cyclic tasks 

.. sw_requirement::
   :id: SWREQ_63a3040ec636
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Checkpoints has to be assigned for each task containers.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00489260,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3246
         * subtype : Functional requirement

   .. verification_criteria::

      verify the check point reached API is called and the WdgM running counter values are updated accordingly

.. sw_requirement::
   :id: SWREQ_f1e1873624fa
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Process Api shall be generated for all the checkpoints present in the task containers.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00489260,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3245
         * subtype : Functional requirement

   .. verification_criteria::

      verify the check point reached API is called and the WdgM running counter values are updated accordingly

------------------------
Functional specification
------------------------

.. sw_requirement::
   :id: SWREQ_393693e8d0ed
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The function :np:`(1)rba_WdgDeadline_GetVersionInfo()` shall return the version information of the module. The version information shall include Module ID, Vendor ID and Vendor specific version information

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00489212 ,RQONE01105590,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3251
         * subtype : Functional requirement

   .. verification_criteria::

      verify the version information returned by the function when valid arguments are passed.verify the DET error reported when invalid arguments are passed

.. sw_requirement::
   :id: SWREQ_49adf74f63fc
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The function :np:`(1)rba_WdgDeadline_MainFunction()` should perform the mode change of WdgM if required. Also, via Checkpoint reached, it shall update the status of a task (typically 10ms) in which this function is scheduled.

   | 


   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00489212, RQONE01105590,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3252
         * subtype : Functional requirement

   .. verification_criteria::

      verify the check point reached API is called and the WdgM running counter values are updated accordingly.Verify the mode value before and after the start of OS cyclic tasks 

.. sw_requirement::
   :id: SWREQ_00796c161f97
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   rba_WdgDeadline module shall provide a proc :np:`(1)rba_WdgDeadline_Application0_Task[Y]_Proc()` (where [Y] -- Task number) shall update the status of a task (typically 1ms & Bg tasks) via Checkpoint reached.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : CSCRM00489212, RQONE01105590,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3253
         * subtype : Functional requirement

   .. verification_criteria::

      verify the check point reached API is called and the WdgM running counter values are updated accordingly

.. sw_requirement::
   :id: SWREQ_0d10b82fa92c
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The function :np:`(1)rba_WdgDeadline_SetMode()` should perform the mode change of WdgM if the same is requested and only background tasks are to be monitored.

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : RQONE01080839, RQONE01105590,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3254
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the mode value before and after the start of OS cyclic tasks by configuring only Bg tasks

~~~~~~~~~~~~~~~~~~~~
Error classification
~~~~~~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_9ca7916af593
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Version Info Api called with invalid pointer ( development)

   RBA_WDGDEADLINE_E_INV_POINTER0x14

   | 


   .. admonition:: Migration

      .. hlist::

         * creator : pku1kor
         * CRQ : CSCRM00489320,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_2927
         * subtype : Functional requirement

   .. verification_criteria::

      verify the DET entries for invalid arguments passed to the function rba_GetVersionInfo

.. sw_requirement::
   :id: SWREQ_d081fcfa5681
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   API service used in wrong context (without Watchdog Manager initialization) (development)

   RBA_WDGDEADLINE_E_WDGM_NOT_INIT0x10

   | 


   .. admonition:: Migration

      .. hlist::

         * creator : pku1kor
         * CRQ : CSCRM00489320,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_2926
         * subtype : Functional requirement

   .. verification_criteria::

      verify the DET entries by changing Global status of WdgM to DEACTIVATED

~~~~~~~~~~~~~~~
Error detection
~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_abdfa554cefe
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The detection of all development errors shall be configurable (on/off) at pre-compile time. A switch shall activate or deactivate the detection of all development errors.

   .. admonition:: Migration

      .. hlist::

         * creator : pku1kor
         * CRQ : CSCRM00489320,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_2929
         * subtype : Functional requirement

   .. verification_criteria::

      verify the generated DET macro based on the configured value

~~~~~~~~~~~~~~~~~~
Error notification
~~~~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_5cb9cac30115
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   Detected development errors shall be reported to the Development Error Tracer (DET) if the DET switch of rba_WdgDeadline is enabled.

   .. admonition:: Migration

      .. hlist::

         * creator : pku1kor
         * CRQ : CSCRM00489320,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_2930
         * subtype : Functional requirement

   .. verification_criteria::

      verify the generated DET macro is set to "STD_ON"

==========
Interfaces
==========

---------------
Imported types 
---------------

.. info::


   |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2848_Word_Document.png|

   .. |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2848_Word_Document.png| image:: ./resources/BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2848_Word_Document.png
      :width: 400px

----------------
Type definitions
----------------

.. info::


   There are no type definitions

--------------------
Function definitions
--------------------

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
rba_WdgDeadline_GetVersionInfo
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_b4600a69707e
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The function :need:`SWREQ_393693e8d0ed.1` shall return the version information of the module. The version information shall include Module ID, Vendor ID and Vendor specific version information

   | 


   |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2952_Word_Document.png|

   | 


   "**Unit1"**: -

   "**Direction"**: Output SW

   .. |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2952_Word_Document.png| image:: ./resources/BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2952_Word_Document.png
      :width: 400px

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00489280,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_2952
         * subtype : Functional requirement

   .. verification_criteria::

      verify the version information returned by the function when valid arguments are passed.verify the DET error reported when invalid arguments are passed.

~~~~~~~~~~~~~~~~~~~~~~~~~~~~
rba_WdgDeadline_MainFunction
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_c05193badecc
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The function :need:`SWREQ_49adf74f63fc.1` should perform the mode change of WdgM if required. Also, via Checkpoint reached, it shall update the status of a task (typically 10ms) in which this function is scheduled.

   | 


   |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2951_Word_Document.png|

   | 


   "**Unit1"**: -

   "**Direction"**: Output SW

   .. |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2951_Word_Document.png| image:: ./resources/BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2951_Word_Document.png
      :width: 400px

   .. admonition:: Migration

      .. hlist::

         * creator : skh8kor
         * CRQ : CSCRM00489280,RQONE0121155, RQONE01105590,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_2951
         * subtype : Functional requirement

   .. verification_criteria::

      verify the check point reached API is called and the WdgM running counter values are updated accordingly.Verify the mode value before and after the start of OS cyclic tasks (if requested). 

~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
rba_WdgDeadline_Application0_Task[Y]_Proc
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_17563aea534a
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The function :need:`SWREQ_00796c161f97.1` (where [Y] -- Task number) shall update the status of a task (typically 1ms & Bg tasks) via Checkpoint reached.

   |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2857_Word_Document.png|

   "**Unit1"**: -

   "**Direction"**: Output SW

   .. |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2857_Word_Document.png| image:: ./resources/BSW_SWS_WDGS_rba_WdgDeadline_RBA_O2857_Word_Document.png
      :width: 400px

   .. admonition:: Migration

      .. hlist::

         * creator : rag2kor
         * CRQ : RQONE01014269, RQONE01105590,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_2857
         * subtype : Functional requirement

   .. verification_criteria::

      verify the check point reached API is called and the WdgM running counter values are updated accordingly.

~~~~~~~~~~~~~~~~~~~~~~~
rba_WdgDeadline_SetMode
~~~~~~~~~~~~~~~~~~~~~~~

.. sw_requirement::
   :id: SWREQ_a4401f23d0da
   :safety_classification: QM
   :satisfies_doors: https://rb-alm-05-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-52394082008461e6-V-960-0018c424-1000017
   :layout: sw_requirement

   The function :need:`SWREQ_0d10b82fa92c.1` should perform the mode change of WdgM if the same is requested and only background tasks are to be monitored.

   | 


   |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O3256_Word_Document.png|

   "**Unit1"**: -

   "**Direction"**: Output SW

   .. |BSW_SWS_WDGS_rba_WdgDeadline_RBA_O3256_Word_Document.png| image:: ./resources/BSW_SWS_WDGS_rba_WdgDeadline_RBA_O3256_Word_Document.png
      :width: 400px

   .. admonition:: Migration

      .. hlist::

         * creator : JGU4KOR
         * CRQ : RQONE01080839,RQONE0121155, RQONE01105590,RQONE02786828
         * UNIQUE_DOORS_ID : PS\-58ba6\_3256
         * subtype : Functional requirement

   .. verification_criteria::

      Verify the mode value before and after the start of OS cyclic tasks by configuring only Bg tasks

-----------------------
Call-back notifications
-----------------------

.. info::


   No callback funtions

