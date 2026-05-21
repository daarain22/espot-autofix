#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2015 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:$
# $Namespace_:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
#**********************************************************************************************************************
#</BASDKey>

package rba_IoDiagPs_Arxml_Ext;
use strict;
use warnings;

#**********************************************************************************************************************
# Generic helper methods for ARXML generation (AUTOSAR template specification level)
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# ArxmlBswModuleDescription: Generate a BSW module description (mainly internal behavior)
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Reference to a hash defining the BSW module details:
#        'ShortName':        Short name of the BSW module
#        'ModuleId':         ID of the BSW module (according to AUTOSAR's "List of Basic Software Modules" spec)
#        'InternalBehavior': Reference to a hash with the following contents:
#                            'ShortName': Short name of the internal behavior
#                            'CalledEntities':      Reference to an array of called entities with the following
#                                                   contents per entity:
#                                                   'ShortName':  Short name of the entity
#                                                   'Entry':      Short name of the BSW module entry implementing this
#                                                                 entry
#                            'SchedulableEntities': Reference to an array of schedulable entities with the following
#                                                   contents per entity:
#                                                   'ShortName':  Short name of the entity
#                                                   'Entry':      Short name of the BSW module entry implementing this
#                                                                 entry
#                            'Events':              Reference to a hash containing event types:
#                                                   'Background': Reference to a hash with the following contents:
#                                                                 'ShortName':   Short name of the event
#                                                                 'StartEntity': Short name of the entity triggered
#                                                                                by this event
#                                                   'Timing':     Reference to a hash with the following contents:
#                                                                 'ShortName':   Short name of the event
#                                                                 'StartEntity': Short name of the entity triggered
#                                                                                by this event
#                                                                 'Period':      Invocation interval in seconds
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlBswModuleDescription
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $data_ph         = $_[1];

  # Generate the beginning of the module description
  ArxmlPackageBegin( $arxmlContext_ph, 'BswModuleDescriptions' );
  ArxmlBlockBegin( $arxmlContext_ph, 'ELEMENTS' );
  ArxmlBlockBegin( $arxmlContext_ph, 'BSW-MODULE-DESCRIPTION' );
  my $nameComponent_s = $data_ph->{'ShortName'};
  ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameComponent_s );
  ArxmlInlineElement( $arxmlContext_ph, 'CATEGORY',   'BSW_MODULE' );
  ArxmlInlineElement( $arxmlContext_ph, 'MODULE-ID',  $data_ph->{'ModuleId'} );

  # Module-related stuff ends here, internal behavior starts
  # -> for systems <AR4, we don't create an internal behavior because scheduling is done manually there
  my $dataIB_ph = $data_ph->{'InternalBehavior'};
  my $nameIB_s  = $dataIB_ph->{'ShortName'};
  if ( $arxmlContext_ph->{'VersionMajor'} >= 4 )
  {

    # Open the internal behavior block
    ArxmlBlockBegin( $arxmlContext_ph, 'INTERNAL-BEHAVIORS' );
    ArxmlBlockBegin( $arxmlContext_ph, 'BSW-INTERNAL-BEHAVIOR' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameIB_s );

    # Generate list of BSW entities
    ArxmlBlockBegin( $arxmlContext_ph, 'ENTITYS' );
    my $pathEntries_s         = ArxmlPathParentPackage($arxmlContext_ph) . '/BswModuleEntrys';
    my $dataCalledEntities_pa = $dataIB_ph->{'CalledEntities'};
    foreach my $dataCalledEntity_ph ( @{$dataCalledEntities_pa} )
    {
      my $pathEntry_s = $pathEntries_s . '/' . $dataCalledEntity_ph->{'Entry'};
      ArxmlBlockBegin( $arxmlContext_ph, 'BSW-CALLED-ENTITY' );
      ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataCalledEntity_ph->{'ShortName'} );
      ArxmlInlineElement( $arxmlContext_ph, 'IMPLEMENTED-ENTRY-REF', $pathEntry_s, 'DEST="BSW-MODULE-ENTRY"' );
      ArxmlBlockEnd( $arxmlContext_ph, 'BSW-CALLED-ENTITY' );
    }
    my $dataSchedulableEntities_pa = $dataIB_ph->{'SchedulableEntities'};
    foreach my $dataSchedulableEntity_ph ( @{$dataSchedulableEntities_pa} )
    {
      my $pathEntry_s = $pathEntries_s . '/' . $dataSchedulableEntity_ph->{'Entry'};
      ArxmlBlockBegin( $arxmlContext_ph, 'BSW-SCHEDULABLE-ENTITY' );
      ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataSchedulableEntity_ph->{'ShortName'} );
      ArxmlInlineElement( $arxmlContext_ph, 'IMPLEMENTED-ENTRY-REF', $pathEntry_s, 'DEST="BSW-MODULE-ENTRY"' );
      ArxmlBlockEnd( $arxmlContext_ph, 'BSW-SCHEDULABLE-ENTITY' );
    }
    ArxmlBlockEnd( $arxmlContext_ph, 'ENTITYS' );

    # Generate list of events
    ArxmlBlockBegin( $arxmlContext_ph, 'EVENTS' );
    my $pathEntities_s          = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s . '/' . $nameIB_s;
    my $dataEvents_ph           = $dataIB_ph->{'Events'};
    my $dataBackgroundEvents_pa = $dataEvents_ph->{'Background'};
    foreach my $dataEvent_ph ( @{$dataBackgroundEvents_pa} )
    {
      my $pathStartEntity_s = $pathEntities_s . '/' . $dataEvent_ph->{'StartEntity'};
      ArxmlBlockBegin( $arxmlContext_ph, 'BSW-BACKGROUND-EVENT' );
      ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataEvent_ph->{'ShortName'} );
      ArxmlInlineElement( $arxmlContext_ph, 'STARTS-ON-EVENT-REF', $pathStartEntity_s,
        'DEST="BSW-SCHEDULABLE-ENTITY"' );
      ArxmlBlockEnd( $arxmlContext_ph, 'BSW-BACKGROUND-EVENT' );
    }
    my $dataTimingEvents_pa = $dataEvents_ph->{'Timing'};
    foreach my $dataEvent_ph ( @{$dataTimingEvents_pa} )
    {
      my $pathStartEntity_s = $pathEntities_s . '/' . $dataEvent_ph->{'StartEntity'};
      ArxmlBlockBegin( $arxmlContext_ph, 'BSW-TIMING-EVENT' );
      ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataEvent_ph->{'ShortName'} );
      ArxmlInlineElement( $arxmlContext_ph, 'STARTS-ON-EVENT-REF', $pathStartEntity_s,
        'DEST="BSW-SCHEDULABLE-ENTITY"' );
      ArxmlInlineElement( $arxmlContext_ph, 'PERIOD', $dataEvent_ph->{'Period'} );
      ArxmlBlockEnd( $arxmlContext_ph, 'BSW-TIMING-EVENT' );
    }
    ArxmlBlockEnd( $arxmlContext_ph, 'EVENTS' );

    # Close the internal behavior block
    ArxmlBlockEnd( $arxmlContext_ph, 'BSW-INTERNAL-BEHAVIOR' );
    ArxmlBlockEnd( $arxmlContext_ph, 'INTERNAL-BEHAVIORS' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'BSW-MODULE-DESCRIPTION' );
  ArxmlBlockEnd( $arxmlContext_ph, 'ELEMENTS' );
  ArxmlPackageEnd( $arxmlContext_ph, 'BswModuleDescriptions' );
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlClientServerOperation: Generate a client server operation
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Name of the client server interface containing this operation
# $_[2]: Reference to a hash defining the operation details:
#        'ShortName': Short name of the operation
#        'Arguments': Reference to an array of arguments:
#                     'ShortName': Short name of the argument
#                     'Type':      Type of the argument (currently supported: boolean, uint8, uint16, uint32, custom_int, custom_void)
#                     'TypeName':  Name of the argument type (only needed for custom types)
#                     'Direction': Direction of the argument (IN, OUT or INOUT)
#        'Errors':    Reference to an array of possible errors (e.g. [ 'E_NOT_OK' ])
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlClientServerOperation
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $nameInterface_s = $_[1];
  my $data_ph         = $_[2];

  # Generate the beginning of the client server operation
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-PROTOTYPE' );
  }
  else
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'CLIENT-SERVER-OPERATION' );
  }
  ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $data_ph->{'ShortName'} );

  # Generate the list of arguments
  ArxmlBlockBegin( $arxmlContext_ph, 'ARGUMENTS' );
  my $dataArguments_pa = $data_ph->{'Arguments'};
  foreach my $dataArgument_ph ( @{$dataArguments_pa} )
  {
    if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'ARGUMENT-PROTOTYPE' );
    }
    else
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'ARGUMENT-DATA-PROTOTYPE' );
    }
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataArgument_ph->{'ShortName'} );
    if ( $dataArgument_ph->{'Type'} eq 'boolean' )
    {
      if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
      {
        ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF', '/types_primitive/Boolean', 'DEST="BOOLEAN-TYPE"' );
      }
      else
      {
        ArxmlInlineElement(
          $arxmlContext_ph, 'TYPE-TREF',
          '/AUTOSAR_Platform/ImplementationDataTypes/boolean',
          'DEST="IMPLEMENTATION-DATA-TYPE"'
        );
      }
    }
    elsif ( $dataArgument_ph->{'Type'} eq 'uint8' )
    {
      if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
      {
        ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF', '/types_primitive/UInt8', 'DEST="INTEGER-TYPE"' );
      }
      else
      {
        ArxmlInlineElement(
          $arxmlContext_ph, 'TYPE-TREF',
          '/AUTOSAR_Platform/ImplementationDataTypes/uint8',
          'DEST="IMPLEMENTATION-DATA-TYPE"'
        );
      }
    }
    elsif ( $dataArgument_ph->{'Type'} eq 'uint16' )
    {
      if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
      {
        ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF', '/types_primitive/UInt16', 'DEST="INTEGER16-TYPE"' );
      }
      else
      {
        ArxmlInlineElement(
          $arxmlContext_ph, 'TYPE-TREF',
          '/AUTOSAR_Platform/ImplementationDataTypes/uint16',
          'DEST="IMPLEMENTATION-DATA-TYPE"'
        );
      }
    }
    elsif ( $dataArgument_ph->{'Type'} eq 'uint32' )
    {
      if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
      {
        ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF', '/types_primitive/UInt32', 'DEST="INTEGER32-TYPE"' );
      }
      else
      {
        ArxmlInlineElement(
          $arxmlContext_ph, 'TYPE-TREF',
          '/AUTOSAR_Platform/ImplementationDataTypes/uint32',
          'DEST="IMPLEMENTATION-DATA-TYPE"'
        );
      }
    }
    elsif ( $dataArgument_ph->{'Type'} eq 'custom_int' )
    {
      my $pathType_s =
        ArxmlPathParentPackage($arxmlContext_ph) . '/'
        . ArxmlPackageNameApplicationDataTypes($arxmlContext_ph) . '/'
        . $dataArgument_ph->{'TypeName'};
      if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
      {
        ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF', $pathType_s, 'DEST="INTEGER-TYPE"' );
      }
      else
      {
        ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF', $pathType_s, 'DEST="APPLICATION-PRIMITIVE-DATA-TYPE"' );
      }
    }
    elsif ( $dataArgument_ph->{'Type'} eq 'custom_void' )
    {
      my $pathType_s =
        ArxmlPathParentPackage($arxmlContext_ph) . '/'
        . ArxmlPackageNameIntegerTypes($arxmlContext_ph) . '/'
        . $dataArgument_ph->{'TypeName'};
      if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
      {
        ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF', $pathType_s, 'DEST="INTEGER-TYPE"' );
      }
      else
      {
        ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF', $pathType_s, 'DEST="IMPLEMENTATION-DATA-TYPE"' );
      }
    }
    else
    {
      conf_process::Exit(
        "ERROR ($arxmlContext_ph->{'ActionName'}): Invalid argument type $dataArgument_ph->{'Type'} specified!");
    }
    ArxmlInlineElement( $arxmlContext_ph, 'DIRECTION', $dataArgument_ph->{'Direction'} );
    if ( $dataArgument_ph->{'Type'} eq 'custom_void' )
    {
      ArxmlInlineElement( $arxmlContext_ph, 'SERVER-ARGUMENT-IMPL-POLICY', 'USE-VOID' );
    }
    if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
    {
      ArxmlBlockEnd( $arxmlContext_ph, 'ARGUMENT-PROTOTYPE' );
    }
    else
    {
      ArxmlBlockEnd( $arxmlContext_ph, 'ARGUMENT-DATA-PROTOTYPE' );
    }
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'ARGUMENTS' );

  # Generate the list of possible errors
  ArxmlBlockBegin( $arxmlContext_ph, 'POSSIBLE-ERROR-REFS' );
  my $dataErrors_pa = $data_ph->{'Errors'};
  foreach my $dataError_s ( @{$dataErrors_pa} )
  {
    my $pathClientServerInterface_s = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameInterface_s;
    ArxmlInlineElement( $arxmlContext_ph, 'POSSIBLE-ERROR-REF', $pathClientServerInterface_s . '/' . $dataError_s,
      'DEST="APPLICATION-ERROR"' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'POSSIBLE-ERROR-REFS' );

  # Generate the end of the client server operation
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-PROTOTYPE' );
  }
  else
  {
    ArxmlBlockEnd( $arxmlContext_ph, 'CLIENT-SERVER-OPERATION' );
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlServiceComponentType: Generate a service component type
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Reference to a hash defining the service component type details:
#        'ShortName':        Short name of the service component type
#        'PPorts':           Reference to an array of provide ports with the following contents per port:
#                            'ShortName': Short name of the port
#                            'Interface': Name of the interface of this port
#        'RPorts':           Reference to an array of require ports with the following contents per port:
#                            'ShortName': Short name of the port
#                            'Interface': Name of the interface of this port
#        'InternalBehavior': Reference to a hash with the following contents:
#                            'ShortName': Short name of the internal behavior
#                            'Events':    Reference to a hash containing event types:
#                                         'OperationInvoked': Reference to an array of operation invoked events
#                                                             with the following contents per event:
#                                                             'ShortName'
#                                                             'OperationInterface'
#                                                             'OperationName'
#                                                             'InvokedOnPPort'
#                                                             'StartRunnable'
#                            'PortApiOptions': Reference to an array of Api options
#                            'Runnables'     : Reference to an array of runnables
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlServiceComponentType
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $data_ph         = $_[1];

  # Generate the beginning of the service component type
  ArxmlPackageBegin( $arxmlContext_ph, ArxmlPackageNameServiceComponentTypes($arxmlContext_ph) );
  ArxmlBlockBegin( $arxmlContext_ph, 'ELEMENTS' );
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'SERVICE-COMPONENT-TYPE' );
  }
  else
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'SERVICE-SW-COMPONENT-TYPE' );
  }
  my $nameComponent_s = $data_ph->{'ShortName'};
  ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameComponent_s );

  # Generate the ports of the service component type
  ArxmlBlockBegin( $arxmlContext_ph, 'PORTS' );
  my $dataPPorts_pa = $data_ph->{'PPorts'};
  foreach my $dataPPort_ph ( @{$dataPPorts_pa} )
  {
    my $pathInterface_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces/' . $dataPPort_ph->{'Interface'};
    ArxmlBlockBegin( $arxmlContext_ph, 'P-PORT-PROTOTYPE' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataPPort_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'PROVIDED-INTERFACE-TREF', $pathInterface_s,
      'DEST="CLIENT-SERVER-INTERFACE"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'P-PORT-PROTOTYPE' );
  }
  my $dataRPorts_pa = $data_ph->{'RPorts'};
  foreach my $dataRPort_ph ( @{$dataRPorts_pa} )
  {
    my $pathInterface_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces/' . $dataRPort_ph->{'Interface'};
    ArxmlBlockBegin( $arxmlContext_ph, 'R-PORT-PROTOTYPE' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataRPort_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'REQUIRED-INTERFACE-TREF', $pathInterface_s,
      'DEST="CLIENT-SERVER-INTERFACE"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'R-PORT-PROTOTYPE' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'PORTS' );

  # Component-related stuff ends here, internal behavior starts
  # -> what is to be generated here is highly AR version dependent
  #    (Note: to ease this generator code, we put the internal behavior
  #     in the same ArPackage as the service component type in AR3)
  my $dataIB_ph = $data_ph->{'InternalBehavior'};
  my $nameIB_s  = $dataIB_ph->{'ShortName'};
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    my $pathComponent_s = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s;
    ArxmlBlockEnd( $arxmlContext_ph, 'SERVICE-COMPONENT-TYPE' );
    ArxmlBlockBegin( $arxmlContext_ph, 'INTERNAL-BEHAVIOR' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameIB_s );
    ArxmlInlineElement( $arxmlContext_ph, 'COMPONENT-REF', $pathComponent_s, 'DEST="SERVICE-COMPONENT-TYPE"' );
  }
  else
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'INTERNAL-BEHAVIORS' );
    ArxmlBlockBegin( $arxmlContext_ph, 'SWC-INTERNAL-BEHAVIOR' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataIB_ph->{'ShortName'} );
  }

  if(defined $dataIB_ph->{'DataTypeMappingSetRef'})
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'DATA-TYPE-MAPPING-REFS' );
    ArxmlInlineElement( $arxmlContext_ph, 'DATA-TYPE-MAPPING-REF', $dataIB_ph->{'DataTypeMappingSetRef'},
      'DEST="DATA-TYPE-MAPPING-SET"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'DATA-TYPE-MAPPING-REFS' );
  }

  # Generate the list of events to which this component reacts
  ArxmlBlockBegin( $arxmlContext_ph, 'EVENTS' );
  my $dataEvents_ph            = $dataIB_ph->{'Events'};
  my $dataOperationsInvoked_pa = $dataEvents_ph->{'OperationInvoked'};
  foreach my $dataOperationInvoked_ph ( @{$dataOperationsInvoked_pa} )
  {
    my $pathComponent_s  = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s;
    my $pathRunnable_s   = $pathComponent_s . '/' . $nameIB_s . '/' . $dataOperationInvoked_ph->{'StartRunnable'};
    my $pathPort_s       = $pathComponent_s . '/' . $dataOperationInvoked_ph->{'InvokedOnPPort'};
    my $pathInterfaces_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces';
    my $pathOperation_s  =
      $pathInterfaces_s . '/'
      . $dataOperationInvoked_ph->{'OperationInterface'} . '/'
      . $dataOperationInvoked_ph->{'OperationName'};
    ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-INVOKED-EVENT' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataOperationInvoked_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'START-ON-EVENT-REF', $pathRunnable_s, 'DEST="RUNNABLE-ENTITY"' );
    ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-IREF' );

    if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
    {
      ArxmlInlineElement( $arxmlContext_ph, 'P-PORT-PROTOTYPE-REF',    $pathPort_s,      'DEST="P-PORT-PROTOTYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'OPERATION-PROTOTYPE-REF', $pathOperation_s, 'DEST="OPERATION-PROTOTYPE"' );
    }
    else
    {
      ArxmlInlineElement( $arxmlContext_ph, 'CONTEXT-P-PORT-REF', $pathPort_s, 'DEST="P-PORT-PROTOTYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'TARGET-PROVIDED-OPERATION-REF',
        $pathOperation_s, 'DEST="CLIENT-SERVER-OPERATION"' );
    }
    ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-IREF' );
    ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-INVOKED-EVENT' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'EVENTS' );

  # Generate port API options
  ArxmlBlockBegin( $arxmlContext_ph, 'PORT-API-OPTIONS' );
  my $dataApiOptions_pa = $dataIB_ph->{'PortApiOptions'};
  foreach my $dataApiOption_ph ( @{$dataApiOptions_pa} )
  {
    my $nameApiOption_s = $dataApiOption_ph->{'ShortName'};
    my $namePPort_s     = $dataApiOption_ph->{'PPort'};
    my $pathPPort_s     = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s . '/' . $namePPort_s;
    my $nameType_s      = $dataApiOption_ph->{'Type'};
    my $pathType_s      = '';

    if($nameType_s eq "custom_int")
    {
       my $typeref = $dataApiOption_ph->{'Typename'};
       $pathType_s      =
         ArxmlPathParentPackage($arxmlContext_ph) . '/'
        . ArxmlPackageNameIntegerTypes($arxmlContext_ph) . '/'
        . $typeref;
    }
    else
    {
       $pathType_s      = '/AUTOSAR_Platform/ImplementationDataTypes/' . $nameType_s;
    }

    my $value_s = $dataApiOption_ph->{'Value'};
    ArxmlBlockBegin( $arxmlContext_ph, 'PORT-API-OPTION' );
    ArxmlInlineElement( $arxmlContext_ph, 'ENABLE-TAKE-ADDRESS', 'false' );
    ArxmlInlineElement( $arxmlContext_ph, 'INDIRECT-API',        'false' );
    ArxmlBlockBegin( $arxmlContext_ph, 'PORT-ARG-VALUES' );

    if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'INTEGER-LITERAL' );
      ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameApiOption_s );
      ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF',  $pathType_s, 'DEST="INTEGER-TYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE',      $value_s );
      ArxmlBlockEnd( $arxmlContext_ph, 'INTEGER-LITERAL' );
    }
    else
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'PORT-DEFINED-ARGUMENT-VALUE' );
      ArxmlBlockBegin( $arxmlContext_ph, 'VALUE' );
      ArxmlBlockBegin( $arxmlContext_ph, 'NUMERICAL-VALUE-SPECIFICATION' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE', $value_s );
      ArxmlBlockEnd( $arxmlContext_ph, 'NUMERICAL-VALUE-SPECIFICATION' );
      ArxmlBlockEnd( $arxmlContext_ph, 'VALUE' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE-TYPE-TREF', $pathType_s, 'DEST="IMPLEMENTATION-DATA-TYPE"' );
      ArxmlBlockEnd( $arxmlContext_ph, 'PORT-DEFINED-ARGUMENT-VALUE' );
    }
    ArxmlBlockEnd( $arxmlContext_ph, 'PORT-ARG-VALUES' );
    ArxmlInlineElement( $arxmlContext_ph, 'PORT-REF', $pathPPort_s, 'DEST="P-PORT-PROTOTYPE"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'PORT-API-OPTION' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'PORT-API-OPTIONS' );


  # Generate runnables
  ArxmlBlockBegin( $arxmlContext_ph, 'RUNNABLES' );
  my $dataRunnables_pa = $dataIB_ph->{'Runnables'};
  foreach my $dataRunnable_ph ( @{$dataRunnables_pa} )
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'RUNNABLE-ENTITY' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataRunnable_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'CAN-BE-INVOKED-CONCURRENTLY', $dataRunnable_ph->{'IsReentrant'} );
    if ( defined( $dataRunnable_ph->{'SynchronousServerCallPoints'} ) )
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'SERVER-CALL-POINTS' );
      foreach my $dataSynchronousServerCallPoint_ph ( @{ $dataRunnable_ph->{'SynchronousServerCallPoints'} } )
      {
        ArxmlBlockBegin( $arxmlContext_ph, 'SYNCHRONOUS-SERVER-CALL-POINT' );
        ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataSynchronousServerCallPoint_ph->{'ShortName'} );
        ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-IREF' );
        my $pathComponent_s  = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s;
        my $pathPort_s       = $pathComponent_s . '/' . $dataSynchronousServerCallPoint_ph->{'InvokedOnRPort'};
        my $pathInterfaces_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces';
        my $pathOperation_s  =
          $pathInterfaces_s . '/'
          . $dataSynchronousServerCallPoint_ph->{'OperationInterface'} . '/'
          . $dataSynchronousServerCallPoint_ph->{'OperationName'};
        if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
        {
          ArxmlInlineElement( $arxmlContext_ph, 'R-PORT-PROTOTYPE-REF', $pathPort_s, 'DEST="R-PORT-PROTOTYPE"' );
          ArxmlInlineElement( $arxmlContext_ph, 'OPERATION-PROTOTYPE-REF', $pathOperation_s,
            'DEST="OPERATION-PROTOTYPE"' );
        }
        else
        {
          ArxmlInlineElement( $arxmlContext_ph, 'CONTEXT-R-PORT-REF', $pathPort_s, 'DEST="R-PORT-PROTOTYPE"' );
          ArxmlInlineElement( $arxmlContext_ph, 'TARGET-REQUIRED-OPERATION-REF',
            $pathOperation_s, 'DEST="CLIENT-SERVER-OPERATION"' );
        }
        ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-IREF' );
        ArxmlBlockEnd( $arxmlContext_ph, 'SYNCHRONOUS-SERVER-CALL-POINT' );
      }
      ArxmlBlockEnd( $arxmlContext_ph, 'SERVER-CALL-POINTS' );
    }
    ArxmlInlineElement( $arxmlContext_ph, 'SYMBOL', $dataRunnable_ph->{'Symbol'} );
    ArxmlBlockEnd( $arxmlContext_ph, 'RUNNABLE-ENTITY' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'RUNNABLES' );

  # Generate the end of the service component type / internal behavior
  ArxmlInlineElement( $arxmlContext_ph, 'SUPPORTS-MULTIPLE-INSTANTIATION', 'false' );
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    ArxmlBlockEnd( $arxmlContext_ph, 'INTERNAL-BEHAVIOR' );
  }
  else
  {
    ArxmlBlockEnd( $arxmlContext_ph, 'SWC-INTERNAL-BEHAVIOR' );
    ArxmlBlockEnd( $arxmlContext_ph, 'INTERNAL-BEHAVIORS' );
    ArxmlBlockEnd( $arxmlContext_ph, 'SERVICE-SW-COMPONENT-TYPE' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'ELEMENTS' );
  ArxmlPackageEnd( $arxmlContext_ph, ArxmlPackageNameServiceComponentTypes($arxmlContext_ph) );
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlServiceComponentTypeWith2PortDefArgs: Generate a service component type which uses 2 port defined arguments
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Reference to a hash defining the service component type details:
#        'ShortName':        Short name of the service component type
#        'PPorts':           Reference to an array of provide ports with the following contents per port:
#                            'ShortName': Short name of the port
#                            'Interface': Name of the interface of this port
#        'RPorts':           Reference to an array of require ports with the following contents per port:
#                            'ShortName': Short name of the port
#                            'Interface': Name of the interface of this port
#        'InternalBehavior': Reference to a hash with the following contents:
#                            'ShortName': Short name of the internal behavior
#                            'Events':    Reference to a hash containing event types:
#                                         'OperationInvoked': Reference to an array of operation invoked events
#                                                             with the following contents per event:
#                                                             'ShortName'
#                                                             'OperationInterface'
#                                                             'OperationName'
#                                                             'InvokedOnPPort'
#                                                             'StartRunnable'
#                            'PortApiOptions': Reference to an array of Api options (2 port defined arguments)
#                            'Runnables'     : Reference to an array of runnables
#----------------------------------------------------------------------------------------------------------------------
sub ArxmlServiceComponentTypeWith2PortDefArgs
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $data_ph         = $_[1];

  # Generate the beginning of the service component type
  ArxmlPackageBegin( $arxmlContext_ph, ArxmlPackageNameServiceComponentTypes($arxmlContext_ph) );
  ArxmlBlockBegin( $arxmlContext_ph, 'ELEMENTS' );
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'SERVICE-COMPONENT-TYPE' );
  }
  else
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'SERVICE-SW-COMPONENT-TYPE' );
  }
  my $nameComponent_s = $data_ph->{'ShortName'};
  ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameComponent_s );

  # Generate the ports of the service component type
  ArxmlBlockBegin( $arxmlContext_ph, 'PORTS' );
  my $dataPPorts_pa = $data_ph->{'PPorts'};
  foreach my $dataPPort_ph ( @{$dataPPorts_pa} )
  {
    my $pathInterface_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces/' . $dataPPort_ph->{'Interface'};
    ArxmlBlockBegin( $arxmlContext_ph, 'P-PORT-PROTOTYPE' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataPPort_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'PROVIDED-INTERFACE-TREF', $pathInterface_s,
      'DEST="CLIENT-SERVER-INTERFACE"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'P-PORT-PROTOTYPE' );
  }
  my $dataRPorts_pa = $data_ph->{'RPorts'};
  foreach my $dataRPort_ph ( @{$dataRPorts_pa} )
  {
    my $pathInterface_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces/' . $dataRPort_ph->{'Interface'};
    ArxmlBlockBegin( $arxmlContext_ph, 'R-PORT-PROTOTYPE' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataRPort_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'REQUIRED-INTERFACE-TREF', $pathInterface_s,
      'DEST="CLIENT-SERVER-INTERFACE"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'R-PORT-PROTOTYPE' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'PORTS' );

  # Component-related stuff ends here, internal behavior starts
  # -> what is to be generated here is highly AR version dependent
  #    (Note: to ease this generator code, we put the internal behavior
  #     in the same ArPackage as the service component type in AR3)
  my $dataIB_ph = $data_ph->{'InternalBehavior'};
  my $nameIB_s  = $dataIB_ph->{'ShortName'};
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    my $pathComponent_s = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s;
    ArxmlBlockEnd( $arxmlContext_ph, 'SERVICE-COMPONENT-TYPE' );
    ArxmlBlockBegin( $arxmlContext_ph, 'INTERNAL-BEHAVIOR' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameIB_s );
    ArxmlInlineElement( $arxmlContext_ph, 'COMPONENT-REF', $pathComponent_s, 'DEST="SERVICE-COMPONENT-TYPE"' );
  }
  else
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'INTERNAL-BEHAVIORS' );
    ArxmlBlockBegin( $arxmlContext_ph, 'SWC-INTERNAL-BEHAVIOR' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataIB_ph->{'ShortName'} );
  }

  if(defined $dataIB_ph->{'DataTypeMappingSetRef'})
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'DATA-TYPE-MAPPING-REFS' );
    ArxmlInlineElement( $arxmlContext_ph, 'DATA-TYPE-MAPPING-REF', $dataIB_ph->{'DataTypeMappingSetRef'},
      'DEST="DATA-TYPE-MAPPING-SET"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'DATA-TYPE-MAPPING-REFS' );
  }

  # Generate the list of events to which this component reacts
  ArxmlBlockBegin( $arxmlContext_ph, 'EVENTS' );
  my $dataEvents_ph            = $dataIB_ph->{'Events'};
  my $dataOperationsInvoked_pa = $dataEvents_ph->{'OperationInvoked'};
  foreach my $dataOperationInvoked_ph ( @{$dataOperationsInvoked_pa} )
  {
    my $pathComponent_s  = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s;
    my $pathRunnable_s   = $pathComponent_s . '/' . $nameIB_s . '/' . $dataOperationInvoked_ph->{'StartRunnable'};
    my $pathPort_s       = $pathComponent_s . '/' . $dataOperationInvoked_ph->{'InvokedOnPPort'};
    my $pathInterfaces_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces';
    my $pathOperation_s  =
      $pathInterfaces_s . '/'
      . $dataOperationInvoked_ph->{'OperationInterface'} . '/'
      . $dataOperationInvoked_ph->{'OperationName'};
    ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-INVOKED-EVENT' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataOperationInvoked_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'START-ON-EVENT-REF', $pathRunnable_s, 'DEST="RUNNABLE-ENTITY"' );
    ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-IREF' );

    if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
    {
      ArxmlInlineElement( $arxmlContext_ph, 'P-PORT-PROTOTYPE-REF',    $pathPort_s,      'DEST="P-PORT-PROTOTYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'OPERATION-PROTOTYPE-REF', $pathOperation_s, 'DEST="OPERATION-PROTOTYPE"' );
    }
    else
    {
      ArxmlInlineElement( $arxmlContext_ph, 'CONTEXT-P-PORT-REF', $pathPort_s, 'DEST="P-PORT-PROTOTYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'TARGET-PROVIDED-OPERATION-REF',
        $pathOperation_s, 'DEST="CLIENT-SERVER-OPERATION"' );
    }
    ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-IREF' );
    ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-INVOKED-EVENT' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'EVENTS' );

  # Generate port API options
  ArxmlBlockBegin( $arxmlContext_ph, 'PORT-API-OPTIONS' );
  my $dataApiOptions_pa = $dataIB_ph->{'PortApiOptions'};
  foreach my $dataApiOption_ph ( @{$dataApiOptions_pa} )
  {
    my $nameApiOption_s = $dataApiOption_ph->{'ShortName'};
    my $namePPort_s     = $dataApiOption_ph->{'PPort'};
    my $pathPPort_s     = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s . '/' . $namePPort_s;
    my $nameType_s      = $dataApiOption_ph->{'Type'};
    my $nameType_2_s    = $dataApiOption_ph->{'Type_2'};
    my $pathType_s      = '';
    my $pathType_2_s    = '';

    if($nameType_s eq "custom_int")
    {
       my $typeref = $dataApiOption_ph->{'Typename'};
       $pathType_s      =
         ArxmlPathParentPackage($arxmlContext_ph) . '/'
        . ArxmlPackageNameIntegerTypes($arxmlContext_ph) . '/'
        . $typeref;
    }
    else
    {
       $pathType_s      = '/AUTOSAR_Platform/ImplementationDataTypes/' . $nameType_s;
    }

    if($nameType_2_s eq "custom_int")
    {
       my $typeref_2 = $dataApiOption_ph->{'Typename_2'};
       $pathType_2_s =
         ArxmlPathParentPackage($arxmlContext_ph) . '/'
        . ArxmlPackageNameIntegerTypes($arxmlContext_ph) . '/'
        . $typeref_2;
    }
    else
    {
       $pathType_2_s      = '/AUTOSAR_Platform/ImplementationDataTypes/' . $nameType_2_s;
    }

    my $value_s = $dataApiOption_ph->{'Value'};
    my $value_2_s = $dataApiOption_ph->{'Value_2'};
    ArxmlBlockBegin( $arxmlContext_ph, 'PORT-API-OPTION' );
    ArxmlInlineElement( $arxmlContext_ph, 'ENABLE-TAKE-ADDRESS', 'false' );
    ArxmlInlineElement( $arxmlContext_ph, 'INDIRECT-API',        'false' );
    ArxmlBlockBegin( $arxmlContext_ph, 'PORT-ARG-VALUES' );

    if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
    {
      #################################
      # 1st port defined argument
      #################################
      ArxmlBlockBegin( $arxmlContext_ph, 'INTEGER-LITERAL' );
      ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameApiOption_s );
      ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF',  $pathType_s, 'DEST="INTEGER-TYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE',      $value_s );
      ArxmlBlockEnd( $arxmlContext_ph, 'INTEGER-LITERAL' );

      #################################
      # 2nd port defined argument
      #################################
      ArxmlBlockBegin( $arxmlContext_ph, 'INTEGER-LITERAL' );
      ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameApiOption_s );
      ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF',  $pathType_2_s, 'DEST="INTEGER-TYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE',      $value_2_s );
      ArxmlBlockEnd( $arxmlContext_ph, 'INTEGER-LITERAL' );
    }
    else
    {
      #################################
      # 1st port defined argument
      #################################
      ArxmlBlockBegin( $arxmlContext_ph, 'PORT-DEFINED-ARGUMENT-VALUE' );
      ArxmlBlockBegin( $arxmlContext_ph, 'VALUE' );
      ArxmlBlockBegin( $arxmlContext_ph, 'NUMERICAL-VALUE-SPECIFICATION' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE', $value_s );
      ArxmlBlockEnd( $arxmlContext_ph, 'NUMERICAL-VALUE-SPECIFICATION' );
      ArxmlBlockEnd( $arxmlContext_ph, 'VALUE' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE-TYPE-TREF', $pathType_s, 'DEST="IMPLEMENTATION-DATA-TYPE"' );
      ArxmlBlockEnd( $arxmlContext_ph, 'PORT-DEFINED-ARGUMENT-VALUE' );
      #################################
      # 2nd port defined argument
      #################################
      ArxmlBlockBegin( $arxmlContext_ph, 'PORT-DEFINED-ARGUMENT-VALUE' );
      ArxmlBlockBegin( $arxmlContext_ph, 'VALUE' );
      ArxmlBlockBegin( $arxmlContext_ph, 'NUMERICAL-VALUE-SPECIFICATION' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE', $value_2_s );
      ArxmlBlockEnd( $arxmlContext_ph, 'NUMERICAL-VALUE-SPECIFICATION' );
      ArxmlBlockEnd( $arxmlContext_ph, 'VALUE' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE-TYPE-TREF', $pathType_2_s, 'DEST="IMPLEMENTATION-DATA-TYPE"' );
      ArxmlBlockEnd( $arxmlContext_ph, 'PORT-DEFINED-ARGUMENT-VALUE' );
    }
    ArxmlBlockEnd( $arxmlContext_ph, 'PORT-ARG-VALUES' );
    ArxmlInlineElement( $arxmlContext_ph, 'PORT-REF', $pathPPort_s, 'DEST="P-PORT-PROTOTYPE"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'PORT-API-OPTION' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'PORT-API-OPTIONS' );


  # Generate runnables
  ArxmlBlockBegin( $arxmlContext_ph, 'RUNNABLES' );
  my $dataRunnables_pa = $dataIB_ph->{'Runnables'};
  foreach my $dataRunnable_ph ( @{$dataRunnables_pa} )
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'RUNNABLE-ENTITY' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataRunnable_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'CAN-BE-INVOKED-CONCURRENTLY', $dataRunnable_ph->{'IsReentrant'} );
    if ( defined( $dataRunnable_ph->{'SynchronousServerCallPoints'} ) )
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'SERVER-CALL-POINTS' );
      foreach my $dataSynchronousServerCallPoint_ph ( @{ $dataRunnable_ph->{'SynchronousServerCallPoints'} } )
      {
        ArxmlBlockBegin( $arxmlContext_ph, 'SYNCHRONOUS-SERVER-CALL-POINT' );
        ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataSynchronousServerCallPoint_ph->{'ShortName'} );
        ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-IREF' );
        my $pathComponent_s  = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s;
        my $pathPort_s       = $pathComponent_s . '/' . $dataSynchronousServerCallPoint_ph->{'InvokedOnRPort'};
        my $pathInterfaces_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces';
        my $pathOperation_s  =
          $pathInterfaces_s . '/'
          . $dataSynchronousServerCallPoint_ph->{'OperationInterface'} . '/'
          . $dataSynchronousServerCallPoint_ph->{'OperationName'};
        if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
        {
          ArxmlInlineElement( $arxmlContext_ph, 'R-PORT-PROTOTYPE-REF', $pathPort_s, 'DEST="R-PORT-PROTOTYPE"' );
          ArxmlInlineElement( $arxmlContext_ph, 'OPERATION-PROTOTYPE-REF', $pathOperation_s,
            'DEST="OPERATION-PROTOTYPE"' );
        }
        else
        {
          ArxmlInlineElement( $arxmlContext_ph, 'CONTEXT-R-PORT-REF', $pathPort_s, 'DEST="R-PORT-PROTOTYPE"' );
          ArxmlInlineElement( $arxmlContext_ph, 'TARGET-REQUIRED-OPERATION-REF',
            $pathOperation_s, 'DEST="CLIENT-SERVER-OPERATION"' );
        }
        ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-IREF' );
        ArxmlBlockEnd( $arxmlContext_ph, 'SYNCHRONOUS-SERVER-CALL-POINT' );
      }
      ArxmlBlockEnd( $arxmlContext_ph, 'SERVER-CALL-POINTS' );
    }
    ArxmlInlineElement( $arxmlContext_ph, 'SYMBOL', $dataRunnable_ph->{'Symbol'} );
    ArxmlBlockEnd( $arxmlContext_ph, 'RUNNABLE-ENTITY' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'RUNNABLES' );

  # Generate the end of the service component type / internal behavior
  ArxmlInlineElement( $arxmlContext_ph, 'SUPPORTS-MULTIPLE-INSTANTIATION', 'false' );
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    ArxmlBlockEnd( $arxmlContext_ph, 'INTERNAL-BEHAVIOR' );
  }
  else
  {
    ArxmlBlockEnd( $arxmlContext_ph, 'SWC-INTERNAL-BEHAVIOR' );
    ArxmlBlockEnd( $arxmlContext_ph, 'INTERNAL-BEHAVIORS' );
    ArxmlBlockEnd( $arxmlContext_ph, 'SERVICE-SW-COMPONENT-TYPE' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'ELEMENTS' );
  ArxmlPackageEnd( $arxmlContext_ph, ArxmlPackageNameServiceComponentTypes($arxmlContext_ph) );
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlECUAbstractionSwComponentType: Generate an ECU abstraction Sw component type
# only AR4.0 is supported
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Reference to a hash defining the ECU abstraction Sw component type details:
#        'ShortName':        Short name of the ECU abstraction Sw component type
#        'PPorts':           Reference to an array of provide ports with the following contents per port:
#                            'ShortName': Short name of the port
#                            'Interface': Name of the interface of this port
#        'RPorts':           Reference to an array of require ports with the following contents per port:
#                            'ShortName': Short name of the port
#                            'Interface': Name of the interface of this port
#        'InternalBehavior': Reference to a hash with the following contents:
#                            'ShortName': Short name of the internal behavior
#                            'DataTypeMappingSetRef': Reference to a DataTypeMappingSet
#                            'Events':    Reference to a hash containing event types:
#                                         'OperationInvoked': Reference to an array of operation invoked events
#                                                             with the following contents per event:
#                                                             'ShortName'
#                                                             'OperationInterface'
#                                                             'OperationName'
#                                                             'InvokedOnPPort'
#                                                             'StartRunnable'
#                            'PortApiOptions': Reference to an array of Api options
#                            'Runnables'     : Reference to an array of runnables
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlECUAbstractionSwComponentType
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $data_ph         = $_[1];

  # Generate the beginning of the ECU abstraction Sw component type
  ArxmlPackageBegin( $arxmlContext_ph, ArxmlPackageNameServiceComponentTypes($arxmlContext_ph) );
  ArxmlBlockBegin( $arxmlContext_ph, 'ELEMENTS' );
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'ECU-ABSTRACTION-COMPONENT-TYPE' );
  }
  else
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'ECU-ABSTRACTION-SW-COMPONENT-TYPE' );
  }
  my $nameComponent_s = $data_ph->{'ShortName'};
  ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameComponent_s );

  # Generate the ports of the service component type
  ArxmlBlockBegin( $arxmlContext_ph, 'PORTS' );
  my $dataPPorts_pa = $data_ph->{'PPorts'};
  foreach my $dataPPort_ph ( @{$dataPPorts_pa} )
  {
    my $pathInterface_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces/' . $dataPPort_ph->{'Interface'};
    ArxmlBlockBegin( $arxmlContext_ph, 'P-PORT-PROTOTYPE' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataPPort_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'PROVIDED-INTERFACE-TREF', $pathInterface_s,
      'DEST="CLIENT-SERVER-INTERFACE"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'P-PORT-PROTOTYPE' );
  }
  my $dataRPorts_pa = $data_ph->{'RPorts'};
  foreach my $dataRPort_ph ( @{$dataRPorts_pa} )
  {
    my $pathInterface_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces/' . $dataRPort_ph->{'Interface'};
    ArxmlBlockBegin( $arxmlContext_ph, 'R-PORT-PROTOTYPE' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataRPort_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'REQUIRED-INTERFACE-TREF', $pathInterface_s,
      'DEST="CLIENT-SERVER-INTERFACE"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'R-PORT-PROTOTYPE' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'PORTS' );

  # Component-related stuff ends here, internal behavior starts
  # -> what is to be generated here is highly AR version dependent
  #    (Note: to ease this generator code, we put the internal behavior
  #     in the same ArPackage as the service component type in AR3)
  my $dataIB_ph = $data_ph->{'InternalBehavior'};
  my $nameIB_s  = $dataIB_ph->{'ShortName'};
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    my $pathComponent_s = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s;
    ArxmlBlockEnd( $arxmlContext_ph, 'ECU-ABSTRACTION-COMPONENT-TYPE' );
    ArxmlBlockBegin( $arxmlContext_ph, 'INTERNAL-BEHAVIOR' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameIB_s );
    ArxmlInlineElement( $arxmlContext_ph, 'COMPONENT-REF', $pathComponent_s, 'DEST="ECU-ABSTRACTION-COMPONENT-TYPE"' );
  }
  else
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'INTERNAL-BEHAVIORS' );
    ArxmlBlockBegin( $arxmlContext_ph, 'SWC-INTERNAL-BEHAVIOR' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataIB_ph->{'ShortName'} );
  }

  if(defined $dataIB_ph->{'DataTypeMappingSetRef'})
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'DATA-TYPE-MAPPING-REFS' );
    ArxmlInlineElement( $arxmlContext_ph, 'DATA-TYPE-MAPPING-REF', $dataIB_ph->{'DataTypeMappingSetRef'},
      'DEST="DATA-TYPE-MAPPING-SET"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'DATA-TYPE-MAPPING-REFS' );
  }

  # Generate the list of events to which this component reacts
  ArxmlBlockBegin( $arxmlContext_ph, 'EVENTS' );
  my $dataEvents_ph            = $dataIB_ph->{'Events'};
  my $dataOperationsInvoked_pa = $dataEvents_ph->{'OperationInvoked'};
  foreach my $dataOperationInvoked_ph ( @{$dataOperationsInvoked_pa} )
  {
    my $pathComponent_s  = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s;
    my $pathRunnable_s   = $pathComponent_s . '/' . $nameIB_s . '/' . $dataOperationInvoked_ph->{'StartRunnable'};
    my $pathPort_s       = $pathComponent_s . '/' . $dataOperationInvoked_ph->{'InvokedOnPPort'};
    my $pathInterfaces_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces';
    my $pathOperation_s  =
      $pathInterfaces_s . '/'
      . $dataOperationInvoked_ph->{'OperationInterface'} . '/'
      . $dataOperationInvoked_ph->{'OperationName'};
    ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-INVOKED-EVENT' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataOperationInvoked_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'START-ON-EVENT-REF', $pathRunnable_s, 'DEST="RUNNABLE-ENTITY"' );
    ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-IREF' );

    if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
    {
      ArxmlInlineElement( $arxmlContext_ph, 'P-PORT-PROTOTYPE-REF',    $pathPort_s,      'DEST="P-PORT-PROTOTYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'OPERATION-PROTOTYPE-REF', $pathOperation_s, 'DEST="OPERATION-PROTOTYPE"' );
    }
    else
    {
      ArxmlInlineElement( $arxmlContext_ph, 'CONTEXT-P-PORT-REF', $pathPort_s, 'DEST="P-PORT-PROTOTYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'TARGET-PROVIDED-OPERATION-REF',
        $pathOperation_s, 'DEST="CLIENT-SERVER-OPERATION"' );
    }
    ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-IREF' );
    ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-INVOKED-EVENT' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'EVENTS' );

  # Generate port API options
  ArxmlBlockBegin( $arxmlContext_ph, 'PORT-API-OPTIONS' );
  my $dataApiOptions_pa = $dataIB_ph->{'PortApiOptions'};
  foreach my $dataApiOption_ph ( @{$dataApiOptions_pa} )
  {
    my $nameApiOption_s = $dataApiOption_ph->{'ShortName'};
    my $namePPort_s     = $dataApiOption_ph->{'PPort'};
    my $pathPPort_s     = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s . '/' . $namePPort_s;
    my $nameType_s      = $dataApiOption_ph->{'Type'};
    my $pathType_s      =
      '/AUTOSAR_Platform/ImplementationDataTypes' . '/'
      . $nameType_s;
    my $value_s = $dataApiOption_ph->{'Value'};
    ArxmlBlockBegin( $arxmlContext_ph, 'PORT-API-OPTION' );
    ArxmlInlineElement( $arxmlContext_ph, 'ENABLE-TAKE-ADDRESS', 'false' );
    ArxmlInlineElement( $arxmlContext_ph, 'INDIRECT-API',        'false' );
    ArxmlBlockBegin( $arxmlContext_ph, 'PORT-ARG-VALUES' );

    if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'INTEGER-LITERAL' );
      ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameApiOption_s );
      ArxmlInlineElement( $arxmlContext_ph, 'TYPE-TREF',  $pathType_s, 'DEST="INTEGER-TYPE"' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE',      $value_s );
      ArxmlBlockEnd( $arxmlContext_ph, 'INTEGER-LITERAL' );
    }
    else
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'PORT-DEFINED-ARGUMENT-VALUE' );
      ArxmlBlockBegin( $arxmlContext_ph, 'VALUE' );
      ArxmlBlockBegin( $arxmlContext_ph, 'NUMERICAL-VALUE-SPECIFICATION' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE', $value_s );
      ArxmlBlockEnd( $arxmlContext_ph, 'NUMERICAL-VALUE-SPECIFICATION' );
      ArxmlBlockEnd( $arxmlContext_ph, 'VALUE' );
      ArxmlInlineElement( $arxmlContext_ph, 'VALUE-TYPE-TREF', $pathType_s, 'DEST="IMPLEMENTATION-DATA-TYPE"' );
      ArxmlBlockEnd( $arxmlContext_ph, 'PORT-DEFINED-ARGUMENT-VALUE' );
    }
    ArxmlBlockEnd( $arxmlContext_ph, 'PORT-ARG-VALUES' );
    ArxmlInlineElement( $arxmlContext_ph, 'PORT-REF', $pathPPort_s, 'DEST="P-PORT-PROTOTYPE"' );
    ArxmlBlockEnd( $arxmlContext_ph, 'PORT-API-OPTION' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'PORT-API-OPTIONS' );

  # Generate runnables
  ArxmlBlockBegin( $arxmlContext_ph, 'RUNNABLES' );
  my $dataRunnables_pa = $dataIB_ph->{'Runnables'};
  foreach my $dataRunnable_ph ( @{$dataRunnables_pa} )
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'RUNNABLE-ENTITY' );
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataRunnable_ph->{'ShortName'} );
    ArxmlInlineElement( $arxmlContext_ph, 'CAN-BE-INVOKED-CONCURRENTLY', $dataRunnable_ph->{'IsReentrant'} );
    if ( defined( $dataRunnable_ph->{'SynchronousServerCallPoints'} ) )
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'SERVER-CALL-POINTS' );
      foreach my $dataSynchronousServerCallPoint_ph ( @{ $dataRunnable_ph->{'SynchronousServerCallPoints'} } )
      {
        ArxmlBlockBegin( $arxmlContext_ph, 'SYNCHRONOUS-SERVER-CALL-POINT' );
        ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $dataSynchronousServerCallPoint_ph->{'ShortName'} );
        ArxmlBlockBegin( $arxmlContext_ph, 'OPERATION-IREF' );
        my $pathComponent_s  = ArxmlPathCurrentPackage($arxmlContext_ph) . '/' . $nameComponent_s;
        my $pathPort_s       = $pathComponent_s . '/' . $dataSynchronousServerCallPoint_ph->{'InvokedOnRPort'};
        my $pathInterfaces_s = ArxmlPathParentPackage($arxmlContext_ph) . '/PortInterfaces';
        my $pathOperation_s  =
          $pathInterfaces_s . '/'
          . $dataSynchronousServerCallPoint_ph->{'OperationInterface'} . '/'
          . $dataSynchronousServerCallPoint_ph->{'OperationName'};
        if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
        {
          ArxmlInlineElement( $arxmlContext_ph, 'R-PORT-PROTOTYPE-REF', $pathPort_s, 'DEST="R-PORT-PROTOTYPE"' );
          ArxmlInlineElement( $arxmlContext_ph, 'OPERATION-PROTOTYPE-REF', $pathOperation_s,
            'DEST="OPERATION-PROTOTYPE"' );
        }
        else
        {
          ArxmlInlineElement( $arxmlContext_ph, 'CONTEXT-R-PORT-REF', $pathPort_s, 'DEST="R-PORT-PROTOTYPE"' );
          ArxmlInlineElement( $arxmlContext_ph, 'TARGET-REQUIRED-OPERATION-REF',
            $pathOperation_s, 'DEST="CLIENT-SERVER-OPERATION"' );
        }
        ArxmlBlockEnd( $arxmlContext_ph, 'OPERATION-IREF' );
        ArxmlBlockEnd( $arxmlContext_ph, 'SYNCHRONOUS-SERVER-CALL-POINT' );
      }
      ArxmlBlockEnd( $arxmlContext_ph, 'SERVER-CALL-POINTS' );
    }
    ArxmlInlineElement( $arxmlContext_ph, 'SYMBOL', $dataRunnable_ph->{'Symbol'} );
    ArxmlBlockEnd( $arxmlContext_ph, 'RUNNABLE-ENTITY' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'RUNNABLES' );

  # Generate the end of the service component type / internal behavior
  ArxmlInlineElement( $arxmlContext_ph, 'SUPPORTS-MULTIPLE-INSTANTIATION', 'false' );
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    ArxmlBlockEnd( $arxmlContext_ph, 'INTERNAL-BEHAVIOR' );
  }
  else
  {
    ArxmlBlockEnd( $arxmlContext_ph, 'SWC-INTERNAL-BEHAVIOR' );
    ArxmlBlockEnd( $arxmlContext_ph, 'INTERNAL-BEHAVIORS' );
    ArxmlBlockEnd( $arxmlContext_ph, 'ECU-ABSTRACTION-SW-COMPONENT-TYPE' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'ELEMENTS' );
  ArxmlPackageEnd( $arxmlContext_ph, ArxmlPackageNameServiceComponentTypes($arxmlContext_ph) );
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlSwcBswMapping: Generate an SWC-BSW mapping
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Reference to a hash defining the BSW module details:
#        'ShortName':           Short name of the SWC BSW mapping
#        'InternalBehavior':    Reference to a hash with the following contents:
#                               'BSW': Reference to a hash describing the properties of the BSW part's behavior
#                                      with the following contents:
#                                      'ShortName':         Short name of the internal behavior
#                                      'DescriptionName':   Short name of the BswModuleDescription containing the beh.
#                               'SWC': Reference to a hash describing the properties of the SWC part's behavior
#                                      with the following contents:
#                                      'ShortName':         Short name of the internal behavior
#                                      'ComponentTypeName': Short name of the BswModuleDescription containing the beh.
#        'CalledEntities':      Reference to an array of called entities with the following contents per entity:
#                                                   'ShortName':  Short name of the BSW entity
#                                                   'Runnable':   Short name of the corresponding SWC runnable
#        'SchedulableEntities': Reference to an array of schedulable entities with the following contents per entity:
#                                                   'ShortName':  Short name of the BSW entity
#                                                   'Runnable':   Short name of the corresponding SWC runnable
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlSwcBswMapping
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $data_ph         = $_[1];

  # For systems <AR4, we don't create a mapping (yet?)
  if ( $arxmlContext_ph->{'VersionMajor'} >= 4 )
  {

    # Generate the beginning of the mapping
    ArxmlPackageBegin( $arxmlContext_ph, 'SwcBswMappings' );
    ArxmlBlockBegin( $arxmlContext_ph, 'ELEMENTS' );
    ArxmlBlockBegin( $arxmlContext_ph, 'SWC-BSW-MAPPING' );
    my $nameMapping_s = $data_ph->{'ShortName'};
    ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $nameMapping_s );

    # Get the full short name paths of the internal behaviors of both the BSW and the SWC parts
    my $dataIB_ph                = $data_ph->{'InternalBehavior'};
    my $dataIBBSW_ph             = $dataIB_ph->{'BSW'};
    my $pathModuleDescriptions_s = ArxmlPathParentPackage($arxmlContext_ph) . '/BswModuleDescriptions';
    my $pathModuleDescription_s  = $pathModuleDescriptions_s . '/' . $dataIBBSW_ph->{'DescriptionName'};
    my $pathModuleIB_s           = $pathModuleDescription_s . '/' . $dataIBBSW_ph->{'ShortName'};
    my $dataIBSWC_ph             = $dataIB_ph->{'SWC'};
    my $pathComponentTypes_s     =
      ArxmlPathParentPackage($arxmlContext_ph) . '/' . ArxmlPackageNameServiceComponentTypes($arxmlContext_ph);
    my $pathComponentType_s   = $pathComponentTypes_s . '/' . $dataIBSWC_ph->{'ComponentTypeName'};
    my $pathComponentTypeIB_s = $pathComponentType_s . '/' . $dataIBSWC_ph->{'ShortName'};

    # Generate the reference to the BSW part's internal behavior
    ArxmlInlineElement( $arxmlContext_ph, 'BSW-BEHAVIOR-REF', $pathModuleIB_s, 'DEST="BSW-INTERNAL-BEHAVIOR"' );

    # Generate the runnable mappings of all called entities
    ArxmlBlockBegin( $arxmlContext_ph, 'RUNNABLE-MAPPINGS' );
    my $dataCalledEntities_pa = $data_ph->{'CalledEntities'};
    foreach my $dataCalledEntity_ph ( @{$dataCalledEntities_pa} )
    {
      my $pathBswEntity_s   = $pathModuleIB_s . '/' . $dataCalledEntity_ph->{'ShortName'};
      my $pathSwcRunnable_s = $pathComponentTypeIB_s . '/' . $dataCalledEntity_ph->{'Runnable'};
      ArxmlBlockBegin( $arxmlContext_ph, 'SWC-BSW-RUNNABLE-MAPPING' );
      ArxmlInlineElement( $arxmlContext_ph, 'BSW-ENTITY-REF',   $pathBswEntity_s,   'DEST="BSW-CALLED-ENTITY"' );
      ArxmlInlineElement( $arxmlContext_ph, 'SWC-RUNNABLE-REF', $pathSwcRunnable_s, 'DEST="RUNNABLE-ENTITY"' );
      ArxmlBlockEnd( $arxmlContext_ph, 'SWC-BSW-RUNNABLE-MAPPING' );
    }

    # Generate the runnable mappings of all schedulable entities
    my $dataSchedulableEntities_pa = $data_ph->{'SchedulableEntities'};
    foreach my $dataSchedulableEntity_ph ( @{$dataSchedulableEntities_pa} )
    {
      my $pathBswEntity_s   = $pathModuleIB_s . '/' . $dataSchedulableEntity_ph->{'ShortName'};
      my $pathSwcRunnable_s = $pathComponentTypeIB_s . '/' . $dataSchedulableEntity_ph->{'Runnable'};
      ArxmlBlockBegin( $arxmlContext_ph, 'SWC-BSW-RUNNABLE-MAPPING' );
      ArxmlInlineElement( $arxmlContext_ph, 'BSW-ENTITY-REF',   $pathBswEntity_s,   'DEST="BSW-SCHEDULABLE-ENTITY"' );
      ArxmlInlineElement( $arxmlContext_ph, 'SWC-RUNNABLE-REF', $pathSwcRunnable_s, 'DEST="RUNNABLE-ENTITY"' );
      ArxmlBlockEnd( $arxmlContext_ph, 'SWC-BSW-RUNNABLE-MAPPING' );
    }
    ArxmlBlockEnd( $arxmlContext_ph, 'RUNNABLE-MAPPINGS' );

    # Generate the reference to the SWC part's internal behavior
    ArxmlInlineElement( $arxmlContext_ph, 'SWC-BEHAVIOR-REF', $pathComponentTypeIB_s, 'DEST="SWC-INTERNAL-BEHAVIOR"' );

    # Generate the end of the mapping
    ArxmlBlockEnd( $arxmlContext_ph, 'SWC-BSW-MAPPING' );
    ArxmlBlockEnd( $arxmlContext_ph, 'ELEMENTS' );
    ArxmlPackageEnd( $arxmlContext_ph, 'SwcBswMappings' );
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlSwcImplementation: Generate an SWC implementation spec
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Reference to a hash defining the SWC implementation details:
#        'ShortName':        Short name of the implementation
#        'Component':        Short name of the related SWC
#        'InternalBehavior': Short name of the internal behavior of the related SWC
#        'VendorId':         Numerical ID identifying the vendor of the related SWC
#        'SwcBswMappingRef': Full short name path to the SwcBswMapping specification (typically in BSWMD)
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlSwcImplementation
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $data_ph         = $_[1];

  # Generate the SWC implementation spec
  my $nameImplementation_s   = $data_ph->{'ShortName'};
  my $nameComponent_s        = $data_ph->{'Component'};
  my $nameInternalBehavior_s = $data_ph->{'InternalBehavior'};
  my $pathInternalBehavior_s = ArxmlPathParentPackage($arxmlContext_ph);
  $pathInternalBehavior_s .= '/' . ArxmlPackageNameServiceComponentTypes($arxmlContext_ph);
  if ( $arxmlContext_ph->{'VersionMajor'} >= 4 )
  {
    $pathInternalBehavior_s .= '/' . $nameComponent_s;
  }
  $pathInternalBehavior_s .= '/' . $nameInternalBehavior_s;
  ArxmlBlockBegin( $arxmlContext_ph, 'SWC-IMPLEMENTATION' );
  ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME',           $nameImplementation_s );
  ArxmlInlineElement( $arxmlContext_ph, 'PROGRAMMING-LANGUAGE', 'C' );
  if ( $arxmlContext_ph->{'VersionMajor'} >= 4 )
  {
    if ( defined( $data_ph->{'SwcBswMappingRef'} ) )
    {
      ArxmlInlineElement( $arxmlContext_ph, 'SWC-BSW-MAPPING-REF', $data_ph->{'SwcBswMappingRef'},
        'DEST="SWC-BSW-MAPPING"' );
    }
  }
  if ( defined( $data_ph->{'VendorId'} ) )
  {
    ArxmlInlineElement( $arxmlContext_ph, 'VENDOR-ID', $data_ph->{'VendorId'} );
  }
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    ArxmlInlineElement( $arxmlContext_ph, 'BEHAVIOR-REF', $pathInternalBehavior_s, 'DEST="INTERNAL-BEHAVIOR"' );
  }
  else
  {
    ArxmlInlineElement( $arxmlContext_ph, 'BEHAVIOR-REF', $pathInternalBehavior_s, 'DEST="SWC-INTERNAL-BEHAVIOR"' );
  }
  ArxmlBlockEnd( $arxmlContext_ph, 'SWC-IMPLEMENTATION' );
}

#**********************************************************************************************************************
# Generic helper methods for ARXML generation (AUTOSAR generic structure level)
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# ArxmlFileBegin: Generate the beginning of an AUTOSAR XML file
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Name of the invoking action
# $_[2]: Version of the ARXML file (e.g. 310, 402, ...)
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlFileBegin
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $nameAction_s    = $_[1];
  my $version_s       = $_[2];

  # Initialize the ARXML file context
  $arxmlContext_ph->{'ActionName'} = $nameAction_s;
  $arxmlContext_ph->{'Contents'}   = '';
  $arxmlContext_ph->{'Elements'}   = [];
  $arxmlContext_ph->{'Indent'}     = 0;
  $arxmlContext_ph->{'Packages'}   = [];

  # Derive major and minor versions plus revision from version string
  if ( $version_s =~ m/([0-9])([0-9])([0-9])/ )
  {
    $arxmlContext_ph->{'VersionMajor'}    = $1;
    $arxmlContext_ph->{'VersionMinor'}    = $2;
    $arxmlContext_ph->{'VersionRevision'} = $3;
    $arxmlContext_ph->{'Version'}         = $version_s;
  }
  else
  {
    conf_process::Exit(
      "ERROR ($arxmlContext_ph->{'ActionName'}): Invalid AUTOSAR schema version $version_s specified!");
  }

  # Generate the opening XML processing instruction including encoding spec
  $arxmlContext_ph->{'Contents'} .= '<?xml version="1.0" encoding="UTF-8"?>';

  # Determine the XML namespace and schema location
  my $xmlns_s;
  my $schemaLocation_s;
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    if ( $arxmlContext_ph->{'Version'} eq '311' )
    {
      $xmlns_s          = 'http://autosar.org/3.1.0';
      $schemaLocation_s = $xmlns_s . ' autosar.xsd';
    }
    elsif ( $arxmlContext_ph->{'Version'} eq '312' )
    {
      $xmlns_s          = 'http://autosar.org/3.1.1';
      $schemaLocation_s = $xmlns_s . ' autosar.xsd';
    }
    elsif ( $arxmlContext_ph->{'Version'} eq '313' )
    {
      $xmlns_s          = 'http://autosar.org/3.1.2';
      $schemaLocation_s = $xmlns_s . ' autosar.xsd';
    }
    elsif ( $arxmlContext_ph->{'Version'} eq '314' )
    {
      $xmlns_s          = 'http://autosar.org/3.1.4';
      $schemaLocation_s = $xmlns_s . ' autosar.xsd';
    }
    elsif ( $arxmlContext_ph->{'Version'} eq '315' )
    {
      $xmlns_s          = 'http://autosar.org/3.1.5';
      $schemaLocation_s = $xmlns_s . ' AUTOSAR.xsd';
    }
    elsif ( $arxmlContext_ph->{'Version'} eq '321' )
    {
      $xmlns_s          = 'http://autosar.org/3.2.1';
      $schemaLocation_s = $xmlns_s . ' AUTOSAR.xsd';
    }
    else
    {
      conf_process::Exit(
"ERROR ($arxmlContext_ph->{'ActionName'}): AUTOSAR schema version $arxmlContext_ph->{'Version'} is not supported!"
      );
    }
  }
  elsif ( $arxmlContext_ph->{'VersionMajor'} == 4 )
  {
    $xmlns_s          = 'http://autosar.org/schema/r4.0';
    $schemaLocation_s = $xmlns_s . ' AUTOSAR_';
    $schemaLocation_s .= $arxmlContext_ph->{'VersionMajor'};
    $schemaLocation_s .= '-';
    $schemaLocation_s .= $arxmlContext_ph->{'VersionMinor'};
    $schemaLocation_s .= '-';
    $schemaLocation_s .= $arxmlContext_ph->{'VersionRevision'};
    $schemaLocation_s .= '.xsd';
  }
  else
  {
    conf_process::Exit(
"ERROR ($arxmlContext_ph->{'ActionName'}): AUTOSAR schema major version $arxmlContext_ph->{'VersionMajor'} is not supported!"
    );
  }

  # Generate the opening AUTOSAR element
  my $arxmlAttr_s = '';
  $arxmlAttr_s .= 'xmlns="' . $xmlns_s . '" ';
  $arxmlAttr_s .= 'xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" ';
  $arxmlAttr_s .= 'xsi:schemaLocation="' . $schemaLocation_s . '"';
  ArxmlBlockBegin( $arxmlContext_ph, 'AUTOSAR', $arxmlAttr_s );
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlFileEnd: Generate the end of an AUTOSAR XML file
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Name of the ARXML file to be written
# $_[2]: Directory of the ARXML file to be written
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlFileEnd
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $nameGenFile_s   = $_[1];
  my $dirGenFile_s    = $_[2];

  # Generate the final closing AUTOSAR tag
  ArxmlBlockEnd( $arxmlContext_ph, 'AUTOSAR' );

  # Check that the element stack is empty and that indentation is at zero
  if ( ( @{ $arxmlContext_ph->{'Elements'} } != 0 ) || ( $arxmlContext_ph->{'Indent'} != 0 ) )
  {
    conf_process::Exit("ERROR ($arxmlContext_ph->{'ActionName'}): Internal problem occured during ARXML generation!");
  }

  # Enter a log entry and generate the ARXML file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirGenFile_s . $nameGenFile_s, $arxmlContext_ph->{'Contents'} );
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlPackagesBegin: Generate the beginning of an ArPackages section
#
# Parameters:
# $_[0]: Reference to the ARXML file context
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlPackagesBegin
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];

  # Generate the AR-PACKAGES block start (not straightforward in AR3.x case)
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    if ( @{ $arxmlContext_ph->{'Packages'} } != 0 )
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'SUB-PACKAGES' );
    }
    else
    {
      ArxmlBlockBegin( $arxmlContext_ph, 'TOP-LEVEL-PACKAGES' );
    }
  }
  else
  {
    ArxmlBlockBegin( $arxmlContext_ph, 'AR-PACKAGES' );
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlPackagesEnd: Generate the end of an ArPackages section
#
# Parameters:
# $_[0]: Reference to the ARXML file context
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlPackagesEnd
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];

  # Generate the AR-PACKAGES block end (not straightforward in AR3.x case)
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    if ( @{ $arxmlContext_ph->{'Packages'} } != 0 )
    {
      ArxmlBlockEnd( $arxmlContext_ph, 'SUB-PACKAGES' );
    }
    else
    {
      ArxmlBlockEnd( $arxmlContext_ph, 'TOP-LEVEL-PACKAGES' );
    }
  }
  else
  {
    ArxmlBlockEnd( $arxmlContext_ph, 'AR-PACKAGES' );
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlPackageBegin: Generate the beginning of an ArPackage
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Name of the package
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlPackageBegin
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $namePackage_s   = $_[1];

  # Generate the AR-PACKAGE beginning
  ArxmlBlockBegin( $arxmlContext_ph, 'AR-PACKAGE' );
  ArxmlInlineElement( $arxmlContext_ph, 'SHORT-NAME', $namePackage_s );

  # Push the current package on the package stack
  push ( @{ $arxmlContext_ph->{'Packages'} }, $namePackage_s );
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlPackageEnd: Generate the end of an ArPackage
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Name of the package
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlPackageEnd
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $namePackage_s   = $_[1];

  # Check proper nesting of ARXML packages
  my $namePackageOpening_s = pop ( @{ $arxmlContext_ph->{'Packages'} } );
  if ( !defined($namePackageOpening_s) || ( $namePackageOpening_s ne $namePackage_s ) )
  {
    conf_process::Exit("ERROR ($arxmlContext_ph->{'ActionName'}): Improper nesting of packages ".
                       "detected during ARXML generation while trying to close package $namePackage_s!");
  }

  # Generate the AR-PACKAGE end
  ArxmlBlockEnd( $arxmlContext_ph, 'AR-PACKAGE' );
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlPathCurrentPackage: Return the short name path of the current ArPackage hierarchy
#
# Parameters:
# $_[0]: Reference to the ARXML file context
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlPathCurrentPackage
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];

  # Determine the short name path of the current ArPackage hierarchy
  my @arPackages_a = @{ $arxmlContext_ph->{'Packages'} };
  my $path_s = '/' . join ( '/', @arPackages_a );
  return $path_s;
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlPathParentPackage: Return the short name path of the parent's ArPackage hierarchy
#
# Parameters:
# $_[0]: Reference to the ARXML file context
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlPathParentPackage
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];

  # Determine the short name path of the parent's ArPackage hierarchy
  my @arPackages_a = @{ $arxmlContext_ph->{'Packages'} };
  pop @arPackages_a;    # Remove current ArPackage from hierarchy (typically, this is the <Kind> package)
  my $path_s = '/' . join ( '/', @arPackages_a );
  return $path_s;
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlPackageNameApplicationDataTypes: Return the name of the ArPackage for integer types
#
# Parameters:
# $_[0]: Reference to the ARXML file context
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlPackageNameApplicationDataTypes
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];

  # Determine the name of the ArPackage for ApplicationDataTypes
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    return 'ApplicationDataTypes';
  }
  else
  {
    return 'ApplicationDataTypes';
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlPackageNameIntegerTypes: Return the name of the ArPackage for integer types
#
# Parameters:
# $_[0]: Reference to the ARXML file context
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlPackageNameIntegerTypes
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];

  # Determine the name of the ArPackage for integer types
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    return 'IntegerTypes';
  }
  else
  {
    return 'ImplementationDataTypes';
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlPackageNameServiceComponentTypes: Return the name of the ArPackage for service component types
#
# Parameters:
# $_[0]: Reference to the ARXML file context
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlPackageNameServiceComponentTypes
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];

  # Determine the name of the ArPackage for service component types
  if ( $arxmlContext_ph->{'VersionMajor'} < 4 )
  {
    return 'ServiceComponentTypes';
  }
  else
  {
    return 'SwComponentTypes';
  }
}

#**********************************************************************************************************************
# Generic helper methods for ARXML generation (plain XML level)
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# ArxmlBlockBegin: Generate the beginning of a block element
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Name of the block element
# $_[2]: Attribute(s) of the element (optional)
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlBlockBegin
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $nameElement_s   = $_[1];
  my $arxmlAttr_s     = $_[2];

  # Generate the block begin tag
  $arxmlContext_ph->{'Contents'} .= "\n";
  $arxmlContext_ph->{'Contents'} .= ' ' x $arxmlContext_ph->{'Indent'};
  $arxmlContext_ph->{'Contents'} .= '<' . $nameElement_s;
  if ( defined($arxmlAttr_s) )
  {

    # Attributes have been provided
    $arxmlContext_ph->{'Contents'} .= ' ' . $arxmlAttr_s;
  }
  $arxmlContext_ph->{'Contents'} .= '>';

  # Indent two spaces
  $arxmlContext_ph->{'Indent'} += 2;

  # Push the current element on the element stack
  push ( @{ $arxmlContext_ph->{'Elements'} }, $nameElement_s );
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlBlockEnd: Generate the end of a block element
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Name of the block element
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlBlockEnd
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $nameElement_s   = $_[1];

  # Check proper nesting of ARXML elements
  my $nameElementOpening_s = pop ( @{ $arxmlContext_ph->{'Elements'} } );
  if ( !defined($nameElementOpening_s) || ( $nameElementOpening_s ne $nameElement_s ) )
  {
    conf_process::Exit("ERROR ($arxmlContext_ph->{'ActionName'}): Improper nesting of elements detected ".
                       "during ARXML generation while trying to write closing tag $nameElement_s!");
  }

  # Outdent two spaces
  $arxmlContext_ph->{'Indent'} -= 2;
  if ( $arxmlContext_ph->{'Indent'} < 0 )
  {
    conf_process::Exit("ERROR ($arxmlContext_ph->{'ActionName'}): Internal problem occured during ARXML generation!");
  }

  # Generate the block end tag
  $arxmlContext_ph->{'Contents'} .= "\n";
  $arxmlContext_ph->{'Contents'} .= ' ' x $arxmlContext_ph->{'Indent'};
  $arxmlContext_ph->{'Contents'} .= '</' . $nameElement_s . '>';
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlInlineElement: Generate an inline element
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Name of the inline element
# $_[2]: Contents of the inline element
# $_[3]: Attribute(s) of the element (optional)
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlInlineElement
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $nameElement_s   = $_[1];
  my $arxmlContents_s = $_[2];
  my $arxmlAttr_s     = $_[3];

  # Generate the inline element
  $arxmlContext_ph->{'Contents'} .= "\n";
  $arxmlContext_ph->{'Contents'} .= ' ' x $arxmlContext_ph->{'Indent'};
  $arxmlContext_ph->{'Contents'} .= '<' . $nameElement_s;
  if ( defined($arxmlAttr_s) )
  {

    # Attributes have been provided
    $arxmlContext_ph->{'Contents'} .= ' ' . $arxmlAttr_s;
  }
  $arxmlContext_ph->{'Contents'} .= '>';
  $arxmlContext_ph->{'Contents'} .= ArxmlEscapeSpecialChars($arxmlContents_s);
  $arxmlContext_ph->{'Contents'} .= '</' . $nameElement_s . '>';
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlCommentLine: Generate a comment line
#
# Parameters:
# $_[0]: Reference to the ARXML file context
# $_[1]: Comment text
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlCommentLine
{

  # Store supplied information
  my $arxmlContext_ph = $_[0];
  my $comment_s       = $_[1];

  # Add a comment line to the ARXML
  $arxmlContext_ph->{'Contents'} .= "\n";
  $arxmlContext_ph->{'Contents'} .= ' ' x $arxmlContext_ph->{'Indent'};
  $arxmlContext_ph->{'Contents'} .= '<!-- ';
  $arxmlContext_ph->{'Contents'} .= $comment_s;
  $arxmlContext_ph->{'Contents'} .= ' -->';
}

#----------------------------------------------------------------------------------------------------------------------
# ArxmlEscapeSpecialChars: Replace characters reserved in XML to their entity representation
#
# Parameters:
# $_[0]: Text to be escaped
#----------------------------------------------------------------------------------------------------------------------

sub ArxmlEscapeSpecialChars
{

  # Store supplied information
  my $text_s = $_[0];

  # Replace all reserved characters
  $text_s =~ s/&/&amp;/g;
  $text_s =~ s/\"/&quot;/g;
  $text_s =~ s/'/&apos;/g;
  $text_s =~ s/</&lt;/g;
  $text_s =~ s/>/&gt;/g;

  # Return the result
  return $text_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
  1;
}
