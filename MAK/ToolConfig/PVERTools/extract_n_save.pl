
###################################################################################
#                            extract_n_save.pl Version 2.0                        #
###################################################################################
#  The script can be included in PVER directly @ \MAK\ToolConfig\PVERTools\       #
#  it will extract the files and save them in the respective location              #
#                                                                                 #
###################################################################################

#!/usr/local/bin/Perl

use File::Basename;
use Win32;
use Cwd;


   $zipped_files = "inofficial_sources_med.exe";
   print "Filename  : " . $zipped_files   . "\n";


   # extract a zip file
   $extract_exe = system("$zipped_files");


   $unzipped_path = './inofficial_sources_med/';
   print "$unzipped_path \n";

   opendir (DIR1, inofficial_sources_med) or die "Unable to open $path: $!";
   #foreach $file ( @files ) {print "$file\n";}
   chdir( $unzipped_path ) or die "Cant chdir to $dir $!";
    print "DIR CHANGED DONE \n";

   @list_filepath = `DIR /B /S /A:-d` ;
   foreach $file ( @list_filepath ) {print "$file$to_file_path";}
   print "\n\n\n";
   closedir(DIR1);

   chdir"../../../../";
   
   $remove_4m_path = '/MAK/ToolConfig/PVERTools/inofficial_sources_med';
   
   $remove_Length = length($remove_4m_path);
   $bas_directory = getcwd();
   $base_Length = length($bas_directory);
   print "$bas_directory";
   
   print "\n\n\n";
   foreach $file_path ( @list_filepath )
   {
     #print "Old Path: " . $file_path;
     $to_file_path = $file_path;
     $remove_strpart = substr($to_file_path , $base_Length , $remove_Length, "");
     print "\n new Path: " . $to_file_path;
     print "\n old path : $file_path ";
     $change_attrib = `attrib -R $to_file_path \n`;
     print "attrib : $change_attrib  ";
     chop($file_path);                                                  #  to remove \n
     $done = `copy /Y "$file_path" "$to_file_path"`;
     print "done : $done ";
     print "\n";
   }



if($label||$branch||$view)
{
  print("\nPress any key to exit");
  <STDIN>;
}

#getOpenFile()
