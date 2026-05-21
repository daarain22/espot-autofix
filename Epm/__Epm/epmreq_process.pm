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
package epmreq_process;
require Exporter;


use Data::Dumper;

####################################################################################################
# Global variables of this package
####################################################################################################
my  $DB;
my  $srvDir = "";
my  $self_store_dir;      # storage location of the the perl module itself.
my  $eveHndlr;

#Anonymous array containing the paths to the various file types like csource, header, etc...
my $target_path_arr = [];

####################################################################################################
# hmn2fe: Optimize the file list and path list storage
####################################################################################################
#Store indices of every file type in corresponding array given by conf_process
my  %idxPathFileArray =
(
  #Each file type refers to an index within target_path_arr
  paths =>
  {
    csources  => 0,
    headers   => 1,
    asmsources=> 2,
    docu      => 3,
    pavast    => 4,
    report    => 6,
    dumps     => 7,
    pacoin    => 8,
    hexfiles  => 9,
    exports   => 10,
    msg       => 11,
  },
  #Each file type refers to an index within the file list used in sub Register
  fileLists =>
  {
    csources    => 0,
    headers     => 1,
    asmsources  => 2,
    pavast      => 3,
    pacoin      => 4,
    hexfiles    => 5,
    exports     => 6,
    msg         => 7,
  },
);


#
# List of Files to generate
#
my %gen_files = (
                   "csources" =>  [
                                  ],
                    "headers" =>  [
                                  ],
                    "pavast"  =>  [
                                  ],
                );

#List of all perl modules to be loaded
my  @lstModules = qw(
                      epmdb
                      epmsrv
                      epmsrv_msr_gen
                      epmsrv_msr_gen_template
                    );

#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return "Epm_Req";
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
    #   $_[0] is self;
    $target_path_arr = $_[1];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file;

    $self_store_dir  = $_[2];
    if ($genfilelists)
    {

      foreach my $fileType (keys(%gen_files))
      {
        @additional_files = @{$gen_files{$fileType}};
        foreach $file (@additional_files)
        {
            $file = $$target_path_arr[$idxPathFileArray{paths}{$fileType}] . $file;
        }
        push @{$$flist_arr[$idxPathFileArray{fileLists}{$fileType}]}, @additional_files;
      }
    }
    #
    # Push intentions must be specified here
    #
    conf_process::PushIntention(WhoAmI(), "Epm_Hwe");
}




#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------
sub SetGlobals
{
}




#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{
  conf_process::Log("# begin Forward phase for " . WhoAmI() . "\n");
  my  $glob = conf_process::Pop("GLOBDATA");
  $srvDir = $glob->{EPM}{EPMSTORAGE}{content};

  #Create database and store object pointer
  $DB = "epmdb"->New();

  ##################################################################################################
  # Load all perl modules
  ##################################################################################################
  foreach my $mod (@lstModules)
  {
    require $srvDir . $mod . ".pm";
  }

  my  $protConf = conf_process::Pop(WhoAmI());
  my  $err      = "";

  #Loop all requesting features and store their requested parameters
  foreach my $reqFeat (@{$protConf->{Epm_Config}{EPM_REQ_FEAT}})
  {
  	conf_process::Log(WhoAmI() . " requesting: " . Dumper($reqFeat));
    if(epmsrv_basetypes::BaseCheck($reqFeat->{EPM_REQ_FEATCRSBUF}, \$err) == 1)
    {
      my  $reqHCrSBufSize = $DB->Request("EPMHWE_CRS_BUFFERSIZE");
      $reqHCrSBufSize->Add($reqFeat->{EPM_REQ_FEATCRSBUF}{content},
                            $reqFeat->{EPM_REQ_COMPNAME}{content} .
                            "\n(" . $reqFeat->{FileRef} . ")");
    }
    if(epmsrv_basetypes::BaseCheck($reqFeat->{EPM_REQ_FEATCASBUF}, \$err) == 1)
    {
      my  $reqHCaSBufSize = $DB->Request("EPMHWE_CAS_BUFFERSIZE");
      $reqHCaSBufSize->Add($reqFeat->{EPM_REQ_FEATCASBUF}{content},
                            $reqFeat->{EPM_REQ_COMPNAME}{content} .
                            "\n(" . $reqFeat->{FileRef} . ")");
    }
  }

  $eveHndlr = epmreq_evehndlr->New
  (
      whoami      =>  WhoAmI(),
      confdata    =>  $protConf,
      selfstoredir=>  $self_store_dir,
  );
  $eveHndlr->ParseConfData();


}




#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{
  conf_process::Log("# begin Generate phase for " . WhoAmI() . "\n");
  my  @lstGenFiles  = ();

  push @lstGenFiles, $eveHndlr->Generate();

  #Loop all files to be generated and generate the file on harddisc
  foreach my $file (@lstGenFiles)
  {
    my  $path = $$target_path_arr[$idxPathFileArray{paths}{$file->{type}}];
    conf_process::Log("Creating file: " . $path . $file->{name});
    conf_process::GenerateFile($path . $file->{name}, $file->{content});
  }

  my  $chapter =
  {
    type    =>  "CHAPTER",
    title   =>  "Epm feature request configuration",
    id      =>  "Epm_Req",
    content =>  [],
  };

  #Loop all requested parameters and create a table showing all requests and the resulting value
  foreach my $reqName ($DB->RequestList())
  {
    my $req = $DB->Request($reqName);

    my  $subChapter =
    {
      type    =>  "CHAPTER",
      title   =>  "Required feature " . $reqName,
      id      =>  "epmreq" . $reqName,
      content =>
      [
        {
          type    =>  "TABLE",
          colwidths =>  [30,70],
          border    =>  0,
          separator =>  "",
          title     =>  "Feature name: " . $reqName,
          content =>  [
                        ["Description of feature", $req->LongName()],
                        ["Resulting value", $req->Get("max")],
                        ["Configured in feature", $req->Requester("max")]
                      ],
        }
      ],
    };

    my  $table =
    {
      type      =>  "TABLE",
      id        =>  "reqfeat" . $reqName,
      title     =>  "List of all requests for " . $reqName,
      border    =>  1,
      separator =>  "",
      colwidths =>  [60,40],
      header    =>  ["Requesting feature", "Requested value"],
      content   =>  [],
    };
    foreach my $data ($req->ListData())
    {
      $data = $req->Data($data);
      push @{$table->{content}}, [$data->{requester}, $data->{value}];
    }
    push @{$subChapter->{content}}, $table;
    push @{$chapter->{content}}, $subChapter;
  }
  push @{$chapter->{content}}, $eveHndlr->Report();

  $DB->StoreReport(lc(WhoAmI()), $chapter);

}


package epmreq_evehndlr;
use Data::Dumper;

sub New
{
  my  ($ref, %data)  = @_;
  my  $class = ref($ref) || $ref;
  my  $self =
  {
    db            =>  $data{ptdatabase},
    confdata      =>  $data{confdata},
    whoami        =>  $data{whoami},
    selfstoredir  =>  $data{selfstoredir},
    isvalid       =>  0,
    #List of files to be generated by this module
    files =>
    {
      "csources"=>  [],
      "headers"=>  ["epmreq_evehndlr_auto_pub.h"],
      "pavastvariant"=>  ["epmreq_evehndlr_auto_pavast.xml"],
      "report"=>  ["",] ,
    },
    data        =>
    {
      eventids  =>  {},
    },
  };
  bless $self, $class;
  return $self;
}

sub ParseConfData
{
  my  ($self)   = @_;
  my  $abort    =  0;
  my  %lstAbort = ();
  my  %temp = ();

  foreach my $req (@{$self->{confdata}{Epm_Config}{EPM_REQ_FEAT}})
  {
    if(defined($req->{EPM_REQ_EVEHNDLR}))
    {
      foreach my $id (@{$req->{EPM_REQ_EVEHNDLR}})
      {
        #Create new entry if not present yet
        if(!defined($temp{$id->{content}}))
        {
          $temp{$id->{content}}  = {}
        }
        else
        {
          $abort = 1;
          $lstAbort{$id->{content}} = "";
        }
        #Add event handler request
        $temp{$id->{content}}{$req->{EPM_REQ_COMPNAME}{content}} =
        {
          module  =>  $id->{Module},
          fileref =>  $id->{FileRef},
        };
      }
    }
  }
  if($abort)
  {
    my  $message = "One or more event IDs are configured multiple times:\n";

    foreach my $id (keys %lstAbort)
    {
      $message .= "- Event ID '" . $id . "' configured in the following files:\n";
      foreach my $comp (keys(%{$temp{$id}}))
      {
        $message .= "  * " . $temp{$id}{$comp}{fileref} . "\n";
      }
    }
    conf_process::Exit($message . "\n");
  }
  else
  {
    my  $idx  = 0;
    foreach my $eveId (sort(keys(%temp)))
    {
      my  @lst = keys(%{$temp{$eveId}});
      my $module = $temp{$eveId}{$lst[0]};
      my  $event = epmreq_eventid->New(
                                        index   =>  $idx,
                                        module  =>  $lst[0],
                                        fileref =>  $module->{fileref},
                                        id      =>  $eveId,
                                      );
      #Store event ID by ID as well as by index/number
      $self->{data}{eventids}{byid}{$eveId} = $event;
      $self->{data}{eventids}{bynum}{$idx++} = $event;
    }
  }

}

sub Generate
{
  my  ($self) = @_;
  my  @Generate = ();
  my  $numIDs = scalar(keys(%{$self->{data}{eventids}{bynum}}));
  my  $auto_pub_h   = conf_process::GetFileContent($self->{whoami}, $self->{selfstoredir} . $self->{files}{headers}[0] . "t");
  my  $maxLength = epmsrv::GetMaxStringLengthOfArray(keys(%{$self->{data}{eventids}}));
  my  $msr_gen  = epmsrv_msr_gen->New(
                                      sw_feature_long_name            =>  "MEDC17",
                                      sw_feature_category             =>  "FCT",
                                      sw_feature_interface_short_name =>  "EpmSeq_EveHndlr_Auto",
                                      conf_msr_gen_interface_version  => 1,
                                    );
  my  @msrCm  = ();

  #Loop all event IDs and create the enumerator member for it
  if(scalar(keys(%{$self->{data}{eventids}{bynum}})) > 0)
  {
	  foreach my $num (sort(keys(%{$self->{data}{eventids}{bynum}})))
	  {
	    my $event = $self->{data}{eventids}{bynum}{$num};
	    push @msrCm,
	    {
	        V	  =>  $event->Index(),
	        VT	=>  $event->ID(),
	    };
	    my  $replace  = "    " . $event->ID() . "," . " " x ($maxLength - length($event->ID())) . "        // " . $event->Index() . " index of module " . $event->Module();
	    epmsrv::Replace(\$auto_pub_h, "_PLACEHOLDER_FOR_EVENTID_", $replace, ($num < ($numIDs - 1)));
	  }
  }
  else
  {
  	epmsrv::Replace(\$auto_pub_h, "_PLACEHOLDER_FOR_EVENTID_", "", 0);
  }

  #Finalize by last element in TAB-VERB
  push @msrCm,
  {
      V	  	=>  $numIDs,
      VT	=>  "ALL_EVENTS",
  };

  #Create and add the compu-method to MSR
  $msr_gen->AddElement
  (
    {
      'TYPE'        =>  'TAB-VERB',
      'SHORT-NAME'  =>  'EpmSeq_EveId_t',
      'UNIT-REF'    =>  'NO-UNIT',
      'VALUES'      =>  \@msrCm,
      'DOEXPORT'    =>  1,
    }
  );
  ##################################################################################################
  #Add all files to be generated into the return list, containing file name, type and content
  ##################################################################################################
  push @Generate,
  {
    name    =>  ${$self->{files}{headers}}[0],
    type    =>  "headers",
    content =>  $auto_pub_h,
  };
  push @Generate,
  {
    name    =>  ${$self->{files}{pavastvariant}}[0],
    type    =>  "pavast",
    content =>  $msr_gen->GetPaVaCoIn(),
  };

  return @Generate;
}


sub Report
{
  my  ($self) = @_;
  my  $chapter =
  {
    type  =>  "CHAPTER",
    title =>  "Event handler request",
    id    =>  "reqeventhandler",
    content =>  [],
  };
  my  $table  =
  {
    type      =>  "TABLE",
    title     =>  "",
    border    =>  1,
    header    =>  ["Event ID", "Assigned number", "Configured by module", "Configured in file"],
    colwidths =>  [15, 15, 25, 45],
    content   =>  [],
  };
  foreach my $num (sort(keys(%{$self->{data}{eventids}{bynum}})))
  {
    my $event = $self->{data}{eventids}{bynum}{$num};
    push @{$table->{content}},  [$event->ID(), $event->Index(), $event->Module(), $event->File()];

  }
  push @{$chapter->{content}}, $table;
  return $chapter;

}

package epmreq_eventid;
use strict;
use warnings;

sub New
{
  my  ($ref, %data)  = @_;
  my  $class = ref($ref) || $ref;
  my  $self =
  {
      id      =>  $data{id},
      module  =>  $data{module},
      fileref =>  $data{fileref},
      index   =>  $data{index},

  };

  bless $self, $class;
  return $self;
}
sub ID{return $_[0]->{id};}
sub Module{return $_[0]->{module};}
sub File{return $_[0]->{fileref};}
sub Index{return $_[0]->{index};}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

