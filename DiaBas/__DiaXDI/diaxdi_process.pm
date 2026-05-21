#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#    __   __   ___  __
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################
#

package diaxdi_process;
require Exporter;

use conf_process;
use Data::Dumper;

use strict;

####################################################################################################
# Local variables introduced by hmn2fe
####################################################################################################
  # Modules to be loaded. Those module names must correspond to the package name of each module
  # and the script name must be the same, also (in lowercase of course)
  #
  # If in future more modules shall be included into DIAXDI, you simply have to add them in this
  # place. No further changes have to be made, as everything else will be adapted dynamically.
  my  @listModules  = qw(DIAXDI_ATS DIAXDI_AVS DIAXDI_ETC DIAXDI_SIGNALS);

  # Ctrl hash that contains all information that is sampled whilst execution. It'll be an object of
  # type DiaXDI_Ctrl later.
  my  $ctrl         = {};

#
# Local variables inerited by the main program.
#
my $gen_csources_target;
my $gen_headers_target;
#my $gen_asmsources_target;
#my $gen_docu_target;
#my $gen_pavast_target;
#my $logfiles_target;
my $gen_report_target;
my $gen_dumps_target;
#my $gen_pacoin_target;
#my $gen_hexfiles_target
#my $gen_exports_target
#my $gen_msg_target;


my $flist_gen_csources;
my $flist_gen_headers;
#my $flist_gen_asmsources;
#my $flist_gen_pavast;
#my $flist_gen_pacoin;
#my $flist_gen_hexfiles;
#my $flist_gen_exports;
#my $flist_gen_msg;

my $self_store_dir;       # storage location of the the perl module itself.
my  $Myself_store_dir;
my $diaxdi_warnings;    #after all 4 components worked through, this string will have all available warnings

#
# >>> Delete this comment when you use this template <<<
#
# Please use only the variables you really need.
# If you don't create for example pavastfiles you don't need to access to the variable
# $gen_pavast_target and $flist_gen_pavast
#


#
# Files to generate
#
my %gen_files = (
# Commented by: hmn2fe @ 2008-07-03 08:59:32
#                    "csources" => [
#                                     "xyz_auto_conf.c",
#                                  ],
#                    "headers"  => [
#                                     "xyz_auto_conf.h",
#                                  ],
#                    "asmsources" => [
#                                     "xyz_auto_conf.asm",
#                                  ],
#                   "pavast"  =>  [ "xyz_auto_pavast1.xml",
#                                    "xyz_auto_pavast2.xml",
#                                 ],
#                   "pacoin"  =>  [ "xyz_auto_pacoin.xml"
#                                 ],
#                   "hexfiles" => [ "xyz_auto_conf.hex"
#                                 ],
#                   "exports"  => [ "xyz_export.xml"
#                                 ],
#                   "msg"     =>  [ "xyz_auto_msg.xml"
#                                 ],
                );
#
# >>> Delete this comment when you use this template <<<
#
# If you don't create for example pavastfiles in this module you don't need to access to the
# hash key 'pavast'
#




#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return 'DIAXDI';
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
    #   $_[0] is self;
    my  ($self, $target_path_arr, $self_store_dir, $genfilelists, $flist_arr) = @_;
    my  @additional_files = ();
    my  $file    ;

    $Myself_store_dir = $self_store_dir;
    #print STDOUT "\nPhase Register: Myself_store_dir " . $Myself_store_dir . "\n";

    conf_process::Log("# start " . WhoAmI() . " configuration script!\n");
    ################################################################################################
    # Registration of files to be generated
    ################################################################################################
# Commented by: hmn2fe @ 2008-07-03 09:00:49
#     $gen_csources_target  = $$target_path_arr[0];
#     $gen_headers_target   = $$target_path_arr[1];
#     $gen_asmsources_target = $$target_path_arr[2];
#     $gen_docu_target      = $$target_path_arr[3];
#     $gen_pavast_target    = $$target_path_arr[4];
#     $logfiles_target      = $$target_path_arr[5];
     $gen_report_target    = $$target_path_arr[6];
     $gen_dumps_target     = $$target_path_arr[7];
#     $gen_pacoin_target    = $$target_path_arr[8];
#     $gen_hexfiles_target  = $$target_path_arr[9];
#     $gen_exports_target   = $$target_path_arr[10];
#     $gen_msg_target       = $$target_path_arr[11];

    if ($genfilelists)
    {
#        $flist_gen_csources = $$flist_arr[0];
#        $flist_gen_headers  = $$flist_arr[1];
#        $flist_gen_asmsources = $$flist_arr[2];
#        $flist_gen_pavast   = $$flist_arr[3];
#        $flist_gen_pacoin   = $$flist_arr[4];
#        $flist_gen_hexfiles = $$flist_arr[5];
#        $flist_gen_exports  = $$flist_arr[6];
#        $flist_gen_msg      = $$flist_arr[7];

#
# >>> Delete this comment when you use this template <<<
#
# Here you append the files you will generate to the corresponding filelists.
#
# Commented by: hmn2fe @ 2008-07-03 09:33:56
#         @additional_files = @{$gen_files{"csources"}};
#         foreach $file (@additional_files)
#         {
#             $file =~ s/($file)/$gen_csources_target$1/;
#         }
#         push @{$flist_gen_csources}, @additional_files;
#
#         @additional_files = @{$gen_files{"headers"}};
#         foreach $file (@additional_files)
#         {
#             $file =~ s/($file)/$gen_headers_target$1/;
#         }
#         push @{$flist_gen_headers}, @additional_files;
#
#        @additional_files = @{$gen_files{"asmsources"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_asmsources_target$1/;
#        }
#        push @{$flist_gen_asmsources}, @additional_files;

#        @additional_files = @{$gen_files{"pavast"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_pavast_target$1/;
#        }
#        push @{$flist_gen_pavast}, @additional_files;

#        @additional_files = @{$gen_files{"pacoin"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_pacoin_target$1/;
#        }
#        push @{$flist_gen_pacoin}, @additional_files;

#        @additional_files = @{$gen_files{"hexfiles"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_hexfiles_target$1/;
#        }
#        push @{$flist_gen_hexfiles}, @additional_files;

#        @additional_files = @{$gen_files{"exports"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_exports_target$1/;
#        }
#        push @{$flist_gen_exports}, @additional_files;

#        @additional_files = @{$gen_files{"msg"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_msg_target$1/;
#        }
#        push @{$flist_gen_msg}, @additional_files;

    }

    ################################################################################################
    # Main functionality of Register
    ################################################################################################
      ##############################################################################################
      # Register all sub modules
      ##############################################################################################
      #Create the ctrl object that will store all information
      $ctrl = DiaXDI_Ctrl->New();

      #Loop all modules, load the perl script and fetch the push intention from it
      foreach my $module (@listModules)
      {
        #Build script name and path
        my  $fileName = lc($module) . ".pm";
        my  $filePath = $self_store_dir . $fileName;

        if(!(require($filePath)))
        {
          #Require failed, abort...
          conf_process::Exit( WhoAmi() . " loading the submodule " . $module . " failed" .
                              "Please check if the file " . $filePath . " exists"
                            );
        }
        #Store the module information
        $ctrl->AddModule($module, $filePath);
        #Fetch the push intention of this module
        my  @temp = $module->GetPushIntention();
        #The module will return an array of component names, store them in the ctrl hash
        foreach my $pi (@temp)
        {
          $ctrl->AddPushIntention($module, $pi);
        }
      }

      ##############################################################################################
      # Now all push intentions are sampled.
      #
      # Send all push intentions to conf_process, loop all sampled push intentions, check if
      # the intented component exists and place the push intention at conf_process
      ##############################################################################################
      foreach my $pi ($ctrl->GetListOfPushIntentions())
      {
        #Check if the intended component exists at all...
        if(conf_process::IsModuleExistent($pi))
        {
          #Place the push intention
          conf_process::PushIntention( WhoAmI(), $pi);
          conf_process::Log(WhoAmI() . " Sending push intention for: " . $pi);
        }
        else
        {
          #The intended target component does not exist, so push intention must not be sent.
          conf_process::Log(WhoAmI() .  " push intention for " . $pi . " not sent because ".
                             $pi . " component not implemented.");
        }
      }

    # push intention for XDI ULF Module
    if (&conf_process::IsModuleExistent("DSM_XDI_ULF"))
    {
        &conf_process::PushIntention( &WhoAmI(), "DSM_XDI_ULF");
    }

}




#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------
sub SetGlobals
{
#    conf_process::Log("# begin set globals phase for " . WhoAmI() . "\n");

#
# >>> Delete this comment when you use this template <<<
#
# Here you can compute and 'Push' global data.
# Do nothing if nothing global has to be pushed, but this routine must be defined.
# The Log comment is until now optionally, because until now only one perl module pushes to
# the "GLOBDATA" part.
#
}




#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{
  conf_process::Log("# begin forward phase for " . WhoAmI() . "\n");

  #Fetch configuration data from conf_process...
  my  $ptConf = conf_process::Pop(WhoAmI());
  conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_xdi", WhoAmI());

  ##################################################################################################
  # Call all sub module and fetch their return values. Those will be stored in the CTRL hash
  # and pushed to conf_process later...
  ##################################################################################################
  my $report = DiaXDI_Report->new();

  my $errors_available = 0; #test if errors are available
  foreach my $module (@listModules)
  {

    #each underscript receives its own hash using the name of highest tag.
    #since the highest tags for ETC and ATS modules is not DIAXDI_ATS and DIAXDI_ETC anymore,
    #i had to create the "if" structure below.
    my $tag = $module;
    if($module =~ /ETC/)
    {
        $tag = 'DIAXDI_FUNCTION_TESTS';
    }
    if($module =~ /ATS/)
    {
        $tag = 'DIAXDI_ATS_INTERVENTIONS';
    }
    #hmn2fe - Frage: Soll das Modul auch aufgerufen werden, wenn kein Inhalt vorliegt?!?!?
    if(defined($ptConf->{$tag}))
    {
      conf_process::Log(WhoAmI() . " executing " . $module . "...");
      # Call the Exec function and store it's return hash

      #print STDOUT "SelfStoreDir: " . $Myself_store_dir . "\n";

      my  $ptRet = $module->Exec($ptConf->{$tag}, $Myself_store_dir);

      my $errors_hp = $module->GetReport();

        $report->UpdateReport($module->GetPushIntention(), $errors_hp);

        #if the errors are present, stop process after this loop is over
        my $len = keys %{$errors_hp->{errors}};
        if($len != 0)
        {
            $errors_available = 1; #the errors are available
        }

      # Loop all components in the return hash and store them in the push content hash
      foreach my $pi (keys(%{$ptRet}))
      {
        if($ctrl->AddContentForPush($module, $pi, $ptRet->{$pi}) == 0)
        {
          # The module did try to place push content for a module that it hasn't registered
          # beforehand. This surely is a reason for abortion...
          conf_process::Exit(WhoAmI() . " module " . $module . " tried to push content to: " .
                              $pi . " which wasn't registered beforehand.\n" .
                              "Please check " . $ctrl->GetModuleFile($module)
                            );
        }
      }
      conf_process::Log("...done");
    }
    else
    {
        conf_process::Log("No " . $module . "-Elements found. " . WhoAmI() . " skips " . $module . ".");
        #print $module->GetPushIntention(), " has no input hash\n"; #comment this out, when report interface is ready
    }
  }

  $diaxdi_warnings = $report->{warnings};   #save warnings into global variable for Register()

  if($errors_available) #if errors available, stop process
  {
    if (&conf_process::IsModuleExistent("DSM_XDI_ULF"))
    {
      #since we gonna break up, the log file is never gonna be closed automatically.
      #therefore - force to close
        dsmbas_xdi_ulf_process::CloseULFFile();
    }

    conf_process::Exit(WhoAmI() . " errors: " . $report->{errors});
  }

  ##################################################################################################
  # Now, we've sampled all configuration data that shall be pushed to conf_process
  ##################################################################################################


  foreach my $pi ($ctrl->GetListOfPushIntentions())
  {
    # Skip if push target does not exist, e.g. ETC not implemented
    
	# suk4cob: IsModuleExistent check fails in MDG1C confprocess, hence removed for MDG1C!
	#if(conf_process::IsModuleExistent($pi))
    #{
      conf_process::Log(WhoAmI() . " Pushing content to component: " . $pi);
      #Fetch the store data for the push intention and push it to conf_process
      my  $temp = $ctrl->GetContentForPush($pi);
      #Loop all destination nodes in the data and push it's content...
      foreach my $node (keys %{$temp})
      {
        #Handling for multiple nodes, they are passed comma separated and therefore splitted here
        my  @nodes = split(",", $node);
        #Add the intended component at first position, also (This is now the same as [$pi, $node]
        #before)
        unshift @nodes, $pi;
        conf_process::Log("  " . WhoAmI() . " Pushing content destination node: " .
                          join("/", @nodes));
        #Now, the push does not go to "$pi, $node", but to "@nodes", which is the summary of
        #"$pi" and all given nodes
        conf_process::Push(WhoAmI(), \@nodes, $temp->{$node});
      }
    #}
  }
}


#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{
    conf_process::Log("# begin generate phase for " . WhoAmI() . "\n");

# Remove the check and generate the diaxdi_report.txt unconditionally for MDG1 projects. Conditional
# generation is no longer possible because this file is mentioned in BAMF file as the output of 
# Generate Phase(Build Action) and it is expected to be generated by the end of Generate Phase!
#    if (!&conf_process::IsModuleExistent("DSM_XDI_ULF"))
#    {
        conf_process::GenerateFile("$gen_report_target/diaxdi_report.txt", $diaxdi_warnings);
#    }

#
# >>> Delete this comment when you use this template <<<
#
# Compute data you want to write to the output files and generate the output files here.
# Please use the method conf_process::GenerateFile($filename, $filecontent) to generate the
# output files;
#
}

package DiaXDI_Ctrl;

sub New
{
  my  $invocant = shift;
  my  $class    = ref($invocant) || $invocant;
  my  $self =
  {
    pushintentions  =>  {
                          bymodule  =>  {},
                          bypi      =>  {},
                        },
    pushcontent     =>  {
                          bypi  =>  {},
                        },
    modules         =>  {},
  };
  bless $self, $class;
  return $self;
}

####################################################################################################
# AddModule
# Adds a module name and stores it's path
# $_[0] Pointer to DiaXDI_Ctrl object
# $_[1] Name of module
# $_[2] Filename of module
#
# Returns nothing
####################################################################################################
sub AddModule
{
  my  ($self, $module, $path) = @_;
  $self->{modules}{$module} = {
                                filepath  =>  $path,
                              };
}

####################################################################################################
# GetModuleFile
# Returns the filename (with path) of a loaded module
# $_[0] Pointer to DiaXDI_Ctrl object
# $_[1] Name of module
# Returns the filename (with path) of a loaded module
####################################################################################################
sub GetModuleFile
{
  my  ($self, $module) = @_;
  if(defined($self->{modules}{$module}))
  {
    return $self->{modules}{$module}{filepath};
  }
  else
  {
    return "";
  }
}


####################################################################################################
# GetListOfPushIntentions
# Returns the list of all push intentions
# $_[0] Pointer to DiaXDI_Ctrl object
#
# Returns the list of all push intentions as an array
####################################################################################################
sub GetListOfPushIntentions
{
  my  ($self) = @_;
  return sort(keys(%{$self->{pushintentions}{bypi}}));
}

####################################################################################################
# AddPushIntention
# Adds one push intention
# $_[0] Pointer to DiaXDI_Ctrl object
# $_[1] Module that wants to push
# $_[2] Name of push intention
# Returns nothing
####################################################################################################
sub AddPushIntention
{
  my  ($self, $module, $pi) = @_;
  push @{$self->{pushintentions}{bymodule}{$module}}, $pi;
  if(!defined($self->{pushintentions}{bypi}{$pi}))
  {
    $self->{pushintentions}{bypi}{$pi} = {};
  }
  $self->{pushintentions}{bypi}{$pi}{$module} = "";
}

####################################################################################################
# IsAllowedPushIntention
# Returns whether a module is allowed to push to a certain component
#
# $_[0] Pointer to DiaXDI_Ctrl object
# $_[1] Module that wants to push
# $_[2] Name of push intention
# Returns whether a module is allowed to push to a certain component
# 1:  Push is allowed
# 0:  Push wasn't registered, therefore not allowed
####################################################################################################
sub IsAllowedPushIntention
{
  my  ($self, $module, $pi) = @_;
  if(defined($self->{pushintentions}{bypi}{$pi}{$module}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetPushIntentionByModule
# Returns all push intentions for a certain module
# $_[0] Pointer to DiaXDI_Ctrl object
# $_[1] Module name
# Returns all push intentions for a certain module as an array
####################################################################################################
sub GetPushIntentionByModule
{
  my  ($self, $module) = @_;
  if(defined($self->{pushintentions}{bymodule}{$module}))
  {
    return $self->{pushintentions}{bymodule}{$module};
  }
  else
  {
    return [];
  }
}

####################################################################################################
# GetModulesByPushIntention
# Returns all modules that want to push to a certain component
# $_[0] Pointer to DiaXDI_Ctrl object
# $_[1] Push intention name
# Returns all modules that want to push to a certain component as an array
####################################################################################################
sub GetModulesByPushIntention
{
  my  ($self, $pi)  = @_;
  if(defined($self->{pushintentions}{bypi}{$pi}))
  {
    return sort(keys(%{$self->{pushintentions}{bypi}{$pi}}));
  }
  else
  {
    return [];
  }
}

####################################################################################################
# AddContentForPush
# Adds the content that shall be pused to one specific component
# $_[0] Pointer to DiaXDI_Ctrl object
# $_[1] Name of push component
# $_[2] Pointer to hash with content
# Returns whether storing the content succeded or not
# 0:  Failed, probably the component isn't allowed as it wasn't registered beforehand
####################################################################################################
sub AddContentForPush
{
  my  ($self, $module, $name, $cont) = @_;

  if(!defined($self->{pushintentions}{bypi}{$name}))
  {
    return 0;
  }
  else
  {
    #Check, if the hash is already created for the intended component...
    if(!defined($self->{pushcontent}{bypi}{$name}))
    {
      $self->{pushcontent}{bypi}{$name} = {};
    }

    #Loop all node within the data hash
    foreach my $node (keys %{$cont})
    {
      #Check if this node exists already, if not - create an empty array
      if(!defined($self->{pushcontent}{bypi}{$name}{$node}))
      {
        if(ref($cont->{$node}) eq "ARRAY")
        {
          $self->{pushcontent}{bypi}{$name}{$node} = [];
        }
        elsif(ref($cont->{$node}) eq "HASH")
        {
            $self->{pushcontent}{bypi}{$name}{$node} = {};
        }
        else
        {
          #Content must either be a hash or an array, anything else isn't allowed
          conf_process::Exit(WhoAmI() . " Unknown push content!!\nComponent " . $module  .
                              " tried to push scalar content to " . $name . " which isn't allowed".
                              "\nThe problem probably lies within " . $module . ", please " .
                              "contact the responsible person"
                            );
        }
      }
      #Copy all array elements into the node
      if(ref($cont->{$node}) eq "ARRAY")
      {
        foreach  (@{$cont->{$node}})
        {
          push @{$self->{pushcontent}{bypi}{$name}{$node}}, $_;

        }
      }
      elsif(ref($cont->{$node}) eq "HASH")
      {
        foreach my $key (keys %{$cont->{$node}})
        {
          $self->{pushcontent}{bypi}{$name}{$node}{$key} = $cont->{$node}{$key};
        }
      }
      else
      {
        #Can't happen as in this case, DiaXDI would have exited already 25 line before
      }
    }
    return 1;

  }
}

####################################################################################################
# GetContentForPush
# Returns the content that shall be pushed to a component
# $_[0] Pointer to DiaXDI_Ctrl object
# $_[1] Name of push component
# Returns the content that shall be pushed to a component
####################################################################################################
sub GetContentForPush
{
  my  ($self, $name) = @_;
  if(defined($self->{pushcontent}{bypi}{$name}))
  {
    return $self->{pushcontent}{bypi}{$name};
  }
  else
  {
    return {};
  }

}

# this package handles the creation of the report
package DiaXDI_Report;
use Data::Dumper;

sub new
{
    my  $invocant = shift;
    my  $class    = ref($invocant) || $invocant;
    my  $self = {};

    $self->{errors}     = "\n";
    $self->{warnings}   = "DiaXDI configuration report\n" .
                          "-----------------------------------------------------" .
                          "\n\nThis report contains all warnings that occured whilst " .
                          "parsing the DiaXDI configuration. You'll find a list of all " .
                          "warnings\nseparated into the DiagInf components and elements being " .
                          "configured.\n\nPlease note, that DiaXDI always and only works in " .
                          "conjunction with the other DiagInf components, such as ATS, AVS, ETC, ".
                          "Signals\nand you should read their reports also, as they will contain ".
                          "the full information of the configuration.\nThis DiaXDI report will " .
                          "only list the warnings that have happened in DiaXDI directly. ".
                          "All other warnings (or errors) that might\nhappen in DiagInf due to " .
                          "this configuration will be reported in the according components " .
                          "report.\n\nPlease see the other reports for those details:\n" .
                          "ATS:     $gen_report_target".
                          "ats_report.txt\nAVS:     $gen_report_target".
                          "avs_report.txt\nETC:     $gen_report_target".
                          "etc_report.txt\nSignals: $gen_report_target".
                          "signals_report.txt\n\nList of Warnings\n";

    bless $self, $class;
    return $self;
}

# this routine receives the hashref of the errors and warnings and
# adds the contents to the local "errors" and "warnings" strings.
# the both latter strings are used for report.
#
# if available: use DSM_XDI_ULF interface
sub UpdateReport
{
    my  $self         = shift;
    my  $whoami       = shift;    #DiaXDI component that reports
    my  $errors_hp    = shift;    #Pointer to hash containing warnings and errors
    my  $idFinding    = "";       #ID of each finding
    my  $module       = "";
    my  $Message;
    my  $Fileref;
    my  $elmTyp       = "";

    #Mapping table to display the type of configuration item based on the DiagInf target for the ULF
    #logging message
    my  $elmTypes     = {
                          ATS      => "Actuator or Sensor",
                          AVS      => "Adjustment value",
                          ETC      => "Engine test",
                          SIGNALS  => "Signal",
                        };

    ################################################################################################
    #hmn2fe: Please note that in the current version, no info will be reported. This can be
    #changed later on by adding the "infos" type in the category list. Just check the commented
    #code
    ################################################################################################
    #Variant for having "INFOS" in the ULF log file, also
    #my @categories = qw{errors warnings infos};

    #Variant without "INFOS" in the ULF log file
    my @categories = qw{errors warnings};
    ################################################################################################
    #hmn2fe: Please note that in the current version, no info will be reported. This can be
    #changed later on by adding the "infos" type in the category list. Just check the commented
    #code
    ################################################################################################

    #check if DSM_XDI_ULF interface available
    my $DSM_XDI_ULF = 0;
    if (&conf_process::IsModuleExistent("DSM_XDI_ULF"))
    {
        $DSM_XDI_ULF = 1;
    }

    #$subpart: loop variable for "errors", "warnings", "infos"
    foreach my $category (@categories)
    {
        #@keys: List of all element names that caused warnings or errors
        my @elementNames = keys %{$errors_hp->{$category}};

        if(scalar @elementNames == 0)
        {
            next;
        }

        $self->{$category} .= "\t" . $whoami . ":\n";

        #Loop all elements that caused a warning or an error
        foreach my $elementName (@elementNames)
        {
            #$categorySingular contains the category, i.e. either "errors" or "warnings", but the
            #trailing "s" will be removed to get the singular of it...
            my $categorySingular = $category;
            #Remove the "s"
            chop $categorySingular;
            #Fetch all warnings or errors for this element
            my @error_a = @{$errors_hp->{$category}->{$elementName}->{$categorySingular}};

            $self->{$category} .= "\t\tElement: " . $elementName . ".\n";
            for(my $i = 0; $i <= $#error_a; $i++)
            {
                $Message = $error_a[$i]->{message};
                $self->{$category} .= "\t\tMessage: " . $Message . ".\n";
            }
            #Fetch all necessary information from the configuration of the element
            #Name of configuration file
            $Fileref      = $errors_hp->{$category}->{$elementName}->{fileref};
            #SW-FEATURE of configuration
            $module       = $errors_hp->{$category}->{$elementName}->{module};

            #Message ID
            $idFinding    = $errors_hp->{$category}->{$elementName}->{ti};
            #Fetch the type of configuration element, i.e. actuator or Signal,... from XDI target
            $elmTyp = $elmTypes->{$whoami};

            $self->{$category} .= "\t\tFileref: " . $Fileref . ".\n\n";

            # DSM_XDI_ULF part
            if($DSM_XDI_ULF)
            {
              $categorySingular =~ s/ING//g; #make WARN out of WARNING
              $categorySingular =~ s/ERROR/FATAL/i; #make FATAL out of ERROR

              #Call the ULF log function
              dsmbas_xdi_ulf_process::Log
              (
                uc($categorySingular),                    # =>  CATEGORY
                $idFinding,                               # =>  TI
                $elmTyp . " \"" . $elementName .          # =>  DESC
                "\" causes: " . $Message,
                "DIAXDI_" . $whoami,                      # =>  ULF-TOOL-NAME
                $Fileref,                                 # =>  ULF-INCIDENT-URL
                $module,                                  # =>  SW-FEATURE-REF
                {
                  'ULF-SHORT-NAME-PATH' =>  $elementName, # => Name of causing element, it seems as
                                                          #    if the SW-ANALYSER does not support
                                                          #    this feature, therefore the element
                                                          #    name is also in the description
                }
              );
            }
        }
    }
    return;
}

sub dsm_xdi_ulf
{
  return;
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
