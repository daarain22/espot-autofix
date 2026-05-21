#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#
package epm_process;
require Exporter;

use Data::Dumper;

####################################################################################################
# Global variables of this package
####################################################################################################
my  $DB;
my  $target_path_arr = [];

#List of all perl modules to be loaded
my  @lstModules = qw(
                      epmdb
                      epmsrv
                    );

#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return "EPM";
}

#---------------------------------------------------------------------------------------------------
# Register
#
# Get the target paths of the different file types which can be created in this module;
# Append the files which will be created in this file in the corresponding filelists;
# List all push intentions here.
#---------------------------------------------------------------------------------------------------
sub Register
{
  conf_process::Log("# begin Register phase for " . WhoAmI() . "\n");

  $target_path_arr = $_[1];
  $self_store_dir  = $_[2];

  ##################################################################################################
  # Load all perl modules
  ##################################################################################################
  foreach my $mod (@lstModules)
  {
    require $self_store_dir . $mod . ".pm";
  }

  #Create database and store object pointer
  $DB = 'epmdb'->New();

  conf_process::PushIntention(WhoAmI(), "GLOBDATA");
}




#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------
sub SetGlobals
{
  conf_process::Log("# begin SetGlobals phase for " . WhoAmI() . "\n");
    conf_process::Push(WhoAmI(), [ "GLOBDATA" ], {EPM => {EPMSTORAGE => {content => $self_store_dir}}} );
}




#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{

}


#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{
  conf_process::Log("# begin Generate phase for " . WhoAmI() . "\n");
  my  $err  = $DB->GetErrHdlr();

  if($err->HasErrors())
  {
      # Abort execution in case errors have been found
      conf_process::Exit($err->ReportError());
  }


  my  $path = $$target_path_arr[6];

  #Create a report object
  my  $report = epmsrv_reportgen->New(
                                        module  =>  WhoAmI(),
                                        date    =>  epmsrv::GetDate(3),
                                     );
  #Fetch all report chapters from the sub modules. The list of sub modules is stored in this list
  #to maintain the order of chaptes aimed for.
  my  @lstSubReports  = qw(epm_hwe epm_proj epm_req);
  foreach my $subRep (@lstSubReports)
  {
    $report->AddChapter($DB->GetReport($subRep));
  }
  conf_process::Log("All reports: ". Dumper($DB->{reports}));
  conf_process::GenerateFile($path . "epm_report.txt", $report->GetReport());

  #Create the debugging info of error handler. This is only to check the behaviour of BaseCheck
  #at the moment and needs to be finalized, still
  conf_process::GenerateFile($$target_path_arr[7] . "epm_debug_internal.dump", $DB->GetErrHdlr()->ReportError());
}




#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
