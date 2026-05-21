# delib support module
package delib_glbscripts_support;
use strict;
use Data::Dumper;
use Archive::Zip;
use XML::Parser;
use Text::ParseWords;
use Storable qw(dclone);
use Encode;
my $currentRef;
my @refstack;
my $rootRef;
my $PIRef;
my $PITTRef;
my $ignoreRef;
my $condref;
my @imager = ();
my @application_data;
my $ident                = "  ";
my $header               = "";
my $global_return_helper = "";
my $comesNode            = 0;
my $futureNode;
my $comesChar = 0;
my $futureChar;
my $comesCond = 0;
my $tempCond;
my $tempChar;
my $operand              = "";
my $bool                 = 0;
my $parseECUState        = "";
my %parseECUTags         = ();
my $parseECUValueStorage = "";
my $pavastfileName       = "";
my $pver_root            = "";

{
    no warnings 'redefine';

    #how are you
    sub getGrayList {
        my $glcont = shift;
        my %return = ();
        my @array  = split( "\n", $glcont );
        foreach my $elem (@array) {
            if ( $elem !~ /^#/ ) {
                my @temp_array = split( /,/, $elem );
                my $modulevalue = "";
                $modulevalue = $temp_array[0];
                $modulevalue = delib_glbscripts_support::lineCleaner($modulevalue);
                if ( $modulevalue ne "" ) {
                    $return{$modulevalue} = $elem;
                }
            }
        }
        return \%return;
    }

    sub replaceInDocu {
        my $file       = shift;
        my $elementRef = shift;

        my $element = $elementRef;

        $file =~ s/module/$element->{Name}/g;
        $file =~ s/Module/$element->{Name}/g;
        $file =~ s/MODULE/$element->{NAME}/g;
        $file =~ s/prfxxx/$element->{name}/g;
        $file =~ s/PrfXXX/$element->{Name}/g;
        $file =~ s/PRFXXX/$element->{NAME}/g;
        $file =~ s/ACTRELEC/$element->{NAME}/g;
        $file =~ s/ActrElec/$element->{Name}/g;

        #replace BXXX in docu
        if ( $element->{TWINFLOW_FEAT} eq 0 ) {

            #twinflow is not activated. remove bxxx from images
            $file =~ s/BXXX//g;
            $file =~ s/bXXX//g;

            #removed due to sideeffects in binary eps images
            #$file =~ s/BXX//g;
            #$file =~ s/bXX//g;
        }

        #replace all in confdata with the defines.
        my $key = 'abbrevphys';
        if ( exists $element->{$key} ) {
            $file =~ s/$key/$element->{$key}/g;
        }

        return $file;
    }

    sub replaceInTPL {
        my $file       = shift;
        my $elementRef = shift;

        my $element = $elementRef;

        $file =~ s/module/$element->{Name}/g;
        $file =~ s/Module/$element->{Name}/g;
        $file =~ s/MODULE/$element->{NAME}/g;
        $file =~ s/prfxxx/$element->{name}/g;
        $file =~ s/PrfXXX/$element->{Name}/g;
        $file =~ s/PRFXXX/$element->{NAME}/g;

        #replace all in confdata with the defines.
        my $key = 'abbrevphys';
        if ( exists $element->{$key} ) {
            $file =~ s/$key/$element->{$key}/g;
        }

        return $file;
    }

    sub setB1B2 {
        my $file = shift;
        $file =~ s/DELIB_TWINFLOWB1/1/g;
        $file =~ s/DELIB_TWINFLOWB2/2/g;
        $file =~ s/DELIB_TWINFLOW/1/g;
        return $file;
    }

    sub replace {
        my $file               = shift;
        my $element            = shift;
        my $collectiveFeatures = shift;
        my $filename           = shift;
        my $Name;
        my $name;
        my $NAME;
        if ( $element ne "" ) {

            if ( $element->{Name} ne "PrfXXX" ) {
                $file =~ s/module/$element->{Name}/g;
                $file =~ s/Module/$element->{Name}/g;
                $file =~ s/MODULE/$element->{NAME}/g;
                $file =~ s/prfxxx/$element->{name}/g;
                $file =~ s/PrfXXX/$element->{Name}/g;
                $file =~ s/PRFXXX/$element->{NAME}/g;
                $file =~ s/ACTRELEC/$element->{NAME}/g;
                $file =~ s/ActrElec/$element->{Name}/g;
                $file =~ s/compumethod/$element->{compu_method_phys}/g;
            }
            $Name = $element->{Name};
            $name = $element->{name};
            $NAME = $element->{NAME};
            delete $element->{Name};
            delete $element->{name};
            delete $element->{NAME};
        }

        #first replace collective because of feateure beeing a subpart of the col feat
        foreach my $key ( keys %{$collectiveFeatures} ) {
            $file =~ s/$key/$collectiveFeatures->{$key}/g;
        }

        #replace all in confdata with the defines.
        if ( $element ne "" ) {
            foreach my $key ( keys %$element ) {
                if ( $filename =~ /metapavast/ ) {
                    if (   $key =~ /_FEAT/
                        or $key =~ /compu_method/
                        or $key =~ /^abbrevphys/ )
                    {
                        if ( exists $element->{$key}
                            && defined $element->{$key} )
                        {
                            $file =~ s/$key/$element->{$key}/g;
                        }
                    }
                }
                else {
                    if ( exists $element->{$key}
                        && defined $element->{$key} )
                    {
                        $file =~ s/$key/$element->{$key}/g;
                    }
                }
            }
        }
        if ( $element ne "" ) {
            $element->{Name} = $Name;
            $element->{name} = $name;
            $element->{NAME} = $NAME;
        }
        $file =~ s/__/_/g;
        return $file;
    }

    sub replaceBXXXWith {
        my $text     = shift;
        my $repval   = shift;
        my $smallRep = lc $repval;
        $text =~ s/BXXX/$repval/g;
        $text =~ s/bxxx/$smallRep/g;
        return $text;
    }

    sub confdata2conf {
        my $xmlcontent = shift;
        $rootRef    = [];
        $currentRef = $rootRef;

        #create Parser
        my $parser = XML::Parser->new(
            Handlers => {
                Start => \&conv_start,
                End   => \&conv_end,
                Char  => \&conv_char
            }
        );
        $parser->parse($xmlcontent);
        return $rootRef;
    }

    sub conv_start {
        my ( $expat, $element, %attrs ) = @_;
        if ( $element eq 'CONF-ITEM' ) {

            #		my $newElem = [$element];
            #		push @$currentRef, $newElem;
            #		push @refstack,    $currentRef;
            #		$currentRef = $newElem;
        }
        if ( $element eq 'SHORT-NAME' ) {
            $comesNode = 1;
        }
        if ( $element eq 'SW-SYSCOND' ) {
            $comesCond = 1;
        }
        if ( $element eq 'VT' || $element eq 'VF' ) {
            $comesChar = 1;
        }
    }

    sub conv_end {
        my ( $expat, $element ) = @_;

        # from the references stack for the parrent array
        if ( $element eq 'CONF-ITEM' ) {
            $currentRef = pop(@refstack);
        }
        if ( $element eq 'SHORT-NAME' ) {
            $comesNode = 0;
        }
        if ( $element eq 'SW-SYSCOND' ) {
            $comesCond = 0;
            $tempCond  = delib_glbscripts_support::lineCleaner($tempCond);
            if ( $tempCond ne "" ) {
                push @$currentRef, { 'Cond' => $tempCond };
                $tempCond = "";
            }
        }
        if ( $element eq 'VT' || $element eq 'VF' ) {
            $comesChar = 0;
            push @$currentRef, { 'cont' => $tempChar };
            $tempChar = "";
        }
    }

    sub conv_char {
        my ( $expat, $string ) = @_;
        if ( $string =~ /^\s*$/ ) {

            #ignore whitespaces
        }
        else {
            if ($comesNode) {
                my $newElem = [$string];
                push @$currentRef, $newElem;
                push @refstack,    $currentRef;
                $currentRef = $newElem;
            }
            if ($comesCond) {
                $tempCond .= $string;
            }
            if ($comesChar) {
                $tempChar .= $string;
            }
        }
    }

    sub getXML {
        my $xmlcontent = shift;
        $rootRef    = [];
        $currentRef = $rootRef;
        $header     = "";
        my $position = index( $xmlcontent, "<MSRSW>" );
        $header = substr( $xmlcontent, 0, $position );

        #create Parser
        my $parser = XML::Parser->new(
            Handlers => {
                Start => \&handle_start,
                End   => \&handle_end,
                Char  => \&handle_char,
                Proc  => \&handle_proc
            }
        );

        #parse given xmlfile and listen vor the definded events
        $parser->parse($xmlcontent);
        return $rootRef;
    }

    sub handle_start {
        my ( $expat, $element, %attrs ) = @_;

        #check for attributes and add them to the element string
        if (%attrs) {
            while ( my ( $key, $value ) = each(%attrs) ) {
                if ( $key ne 'ID' ) {
                    $element .= " $key=\"$value\"";
                }
            }
        }
        my $newElem = [$element];
        push @$currentRef, $newElem;
        push @refstack,    $currentRef;
        $currentRef = $newElem;
    }

    sub handle_end {
        my ( $expat, $element ) = @_;
        if ( $element eq 'SHORT-NAME' ) {
            my $shortname = pop @$currentRef;
            if ( $shortname ne 'SHORT-NAME' ) {
                if ( $shortname->{'cont'} =~ /\./ ) {

                    # if short name contains periods, it's an ascet imager graphic
                    # -> store to array
                    push @imager, $shortname->{'cont'};
                }
            }
            push @$currentRef, $shortname;
        }

        # from the references stack for the parrent array
        $currentRef = pop(@refstack);
    }

    sub handle_char {
        my ( $expat, $string ) = @_;
        if ( $string =~ /^\s*$/ ) {

            #ignore whitespaces
        }
        else {
            push @$currentRef, { 'cont' => $string };
        }
    }

    sub handle_proc {
        my ( $expat, $target, $data ) = @_;
        if ( $target eq 'delib' ) {
            my @arg_array  = ();
            my @temp_array = shellwords($data);
            foreach my $temp_elem (@temp_array) {
                my @temp_array1 = [ "", "" ];
                @temp_array1 = split( "=", $temp_elem );
                my $key = $temp_array1[0];
                my $val = &clean( $temp_array1[1] )
                  if defined( $temp_array1[1] );
                push @arg_array, { $key => $val };
            }
            foreach my $elem (@arg_array) {
                while ( my ( $key, $val ) = each(%$elem) ) {
                    if ( $key eq "b1b2" ) {
                        if ( $val eq "start" ) {
                            $PIRef = [];
                            push @$currentRef, $PIRef;
                            push @refstack,    $currentRef;
                            $currentRef = $PIRef;
                        }
                        if ( $val eq "stop" ) {

                            #call b1b2
                            my $resultRef = b1b2($currentRef);
                            instertResultAtProcessingInstruction( $rootRef, $PIRef, $resultRef );
                            $currentRef = pop(@refstack);
                        }
                    }
                    if ( $key eq "application" ) {
                        push @application_data, @arg_array;
                        last;
                    }
                    if ( $key eq "TT" ) {
                        if ( $val eq "on" ) {
                            my $type = $data;
                            if ( $type =~ m/.*(TYPE="[A-Z]*").*/ ) {
                                $type =~ s/.*(TYPE="[A-Z]*").*/TT $1/;
                            }
                            elsif ( $type =~ m/.*(TYPE="SW-[A-Z]*").*/ ) {
                                $type =~ s/.*(TYPE="SW-[A-Z]*").*/TT $1/;
                            }
                            $PITTRef = [$type];
                            push @$currentRef, $PITTRef;
                            push @refstack,    $currentRef;
                            $currentRef = $PITTRef;
                        }
                        elsif ( $val eq "off" ) {
                            $currentRef = pop(@refstack);
                        }
                        last;
                    }
                    if ( $key eq "ignore" ) {
                        if ( $val eq "on" ) {
                            $ignoreRef = [];
                            push @refstack, $currentRef;
                            $currentRef = $ignoreRef;
                        }
                        elsif ( $val eq "off" ) {
                            $currentRef = pop(@refstack);
                        }
                    }
                    if ( $key eq "cond" ) {
                        $val =~ s/eq/==/g;
                        $val =~ s/gt/&gt;/g;
                        $val =~ s/lt/&lt;/g;
                        $val =~ s/ge/&gt;=/g;
                        $val =~ s/le/&lt;=/g;
                        $$currentRef[0] .= " SYSCOND=\"$val\"";
                    }
                    if ( $key eq "condrep" ) {
                        $val =~ s/eq/==/g;
                        $val =~ s/gt/&gt;/g;
                        $val =~ s/lt/&lt;/g;
                        $val =~ s/ge/&gt;=/g;
                        $val =~ s/le/&lt;=/g;
                        $$currentRef[0] =~ s/(SYSCOND=\").*?(\")/$1$val$2/;
                    }
                }
            }
        }
    }

    sub clean {
        my $string = shift;
        $string =~ unquote($string);
        $string =~ s/\s$//;
        return $string;
    }

    sub unquote {
        $_[0] =~ s/^(["'])(.+)\1$/$2/;
    }

    sub instertResultAtProcessingInstruction {
        my $rootRef   = shift;
        my $PIRef     = shift;
        my $resultRef = shift;
        my $index     = 0;
        foreach my $element (@$rootRef) {
            if ( ref($element) eq 'ARRAY' ) {
                if ( $element eq $PIRef ) {
                    $rootRef->[$index] = $resultRef;
                }
                else {
                    instertResultAtProcessingInstruction( $element, $PIRef, $resultRef );
                }
            }
            $index++;
        }
    }

    sub b1b2 {
        my $ref    = shift;
        my $retref = [];
        my $wob1b2 = $ref;
        my $b1ref  = dclone($ref);
        my $b2ref  = dclone($ref);
        replaceBXXWith( $wob1b2, '' );
        replaceBXXWith( $b1ref,  'B1' );
        replaceTwinFlow($b1ref);
        replaceBXXWith( $b2ref, 'B2' );
        replaceTwinFlow($b2ref);
        $retref = concenateArray( $wob1b2, $b1ref );
        $retref = concenateArray( $retref, $b2ref );
        return $retref;
    }

    sub concenateArray {
        my $ref1 = shift;
        my $ref2 = shift;
        my @ca   = ( @{$ref1}, @{$ref2} );
        return \@ca;
    }

    sub replaceTwinFlow {
        my $ref = shift;
        my $rep = shift;
        if ( ref($ref) eq 'ARRAY' ) {
            foreach my $elem (@$ref) {
                replaceTwinFlow( $elem, $rep );
            }
        }
        if ( ref($ref) eq 'HASH' ) {
            if (   $ref->{'cont'} =~ /TWINFLOW_FEAT == 0/
                || $ref->{'cont'} =~ /TWINFLOW_FEAT ==0/
                || $ref->{'cont'} =~ /TWINFLOW_FEAT== 0/
                || $ref->{'cont'} =~ /TWINFLOW_FEAT==0/ )
            {
                my $cont = $ref->{'cont'};
                $cont =~ s/TWINFLOW_FEAT == 0/TWINFLOW_FEAT == 1/;
                $cont =~ s/TWINFLOW_FEAT== 0/TWINFLOW_FEAT == 1/;
                $cont =~ s/TWINFLOW_FEAT ==0/TWINFLOW_FEAT == 1/;
                $cont =~ s/TWINFLOW_FEAT==0/TWINFLOW_FEAT == 1/;
                $ref->{'cont'} = $cont;
            }

            #@todo remove elec vom elec
            if (   $ref->{'cont'} =~ /TWINFLOW_FEAT == 0/
                || $ref->{'cont'} =~ /TWINFLOW_FEAT ==0/
                || $ref->{'cont'} =~ /TWINFLOW_FEAT== 0/
                || $ref->{'cont'} =~ /TWINFLOW_FEAT==0/ )
            {
                my $cont = $ref->{'cont'};
                $cont =~ s/TWINFLOW_FEAT == 0/TWINFLOW_FEAT == 1/;
                $cont =~ s/TWINFLOW_FEAT== 0/TWINFLOW_FEAT == 1/;
                $cont =~ s/TWINFLOW_FEAT ==0/TWINFLOW_FEAT == 1/;
                $cont =~ s/TWINFLOW_FEAT==0/TWINFLOW_FEAT == 1/;
                $ref->{'cont'} = $cont;
            }
        }
    }

    sub replaceBXXWith {
        my $ref = shift;
        my $rep = shift;
        if ( ref($ref) eq 'ARRAY' ) {
            foreach my $elem (@$ref) {
                replaceBXXWith( $elem, $rep );
            }
        }
        if ( ref($ref) eq 'HASH' ) {
            if ( $ref->{'cont'} =~ /BXX/ ) {
                my $cont = $ref->{'cont'};
                $cont =~ s/BXX/$rep/g;
                $ref->{'cont'} = $cont;
            }
        }
    }

    sub XMLToString {
        my $arrayRef = shift;
        return XMLToFile( $arrayRef, "" );
    }

    sub XMLToFile {
        my $arrayRef   = shift;
        my $file       = shift;
        my $identLevel = 0;
        $global_return_helper = "";
        if ( $file ne "" ) {
            open( OUT, "> $file" ) || die "Can't open $file for writing.\n";
            $| = 1;
        }
        $global_return_helper .= $header;
        $arrayRef = $arrayRef->[0];
        printNode( $arrayRef, $identLevel );
        if ( $file ne "" ) {
            print OUT $global_return_helper;
            close OUT;
        }
        return $global_return_helper;
    }

    sub printNode {
        my $arrayRef   = shift;
        my $identLevel = shift;
        my $haslf      = shift;
        my @node       = @{$arrayRef};
        my $nodename   = $node[0];
        if ( ref($nodename) ne 'ARRAY' ) {
            shift @node;
        }
        printOpenTag( $nodename, $identLevel, $haslf, \@node, );
        for ( my $i = 0 ; $i < @node ; $i++ ) {
            if ( ref( $node[$i] ) eq 'ARRAY' ) {
                my $lf = 1;
                if (
                    ( $i > 0 && ref( $node[ $i - 1 ] ) eq 'HASH' )
                    || ( $i < @node - 1
                        && ref( $node[ $i + 1 ] ) eq 'HASH' )
                  )
                {
                    $lf = 0;
                }
                printNode( $node[$i], $identLevel + 1, $lf );
            }
            if ( ref( $node[$i] ) eq 'HASH' ) {
                printData( $node[$i] );
            }
        }
        printCloseTag( $nodename, $identLevel, $haslf, \@node );
    }

    sub printOpenTag {
        my $nodename   = shift;
        my $identLevel = shift;
        my $haslf      = shift;
        my $nodeRef    = shift;
        if ($haslf) {
            $global_return_helper .= $ident x $identLevel;
        }
        if ( $nodename =~ /^ARRAY/ ) {

            #ignore
        }
        else {
            $global_return_helper .= "<" . $nodename . ">";
            if ( $haslf && ref( $nodeRef->[0] ) eq 'ARRAY' ) {
                $global_return_helper .= "\n";
            }
        }
    }

    sub printCloseTag {
        my $nodename   = shift;
        my $identLevel = shift;
        my $haslf      = shift;
        my $nodeRef    = shift;
        if ( ref( $nodeRef->[0] ) eq 'ARRAY' ) {
            $global_return_helper .= $ident x $identLevel;
        }
        if ( $nodename =~ /="/ ) {

            #attributes present
            $nodename =~ s/\s.*//;
        }
        if ( $nodename =~ /^ARRAY/ ) {

            #ignore
        }
        else {
            $global_return_helper .= "</" . $nodename . ">";
            if ($haslf) {
                $global_return_helper .= "\n";
            }
        }
    }

    sub printData {
        my $href    = shift;
        my $content = "";
        if ( exists $href->{'cont'} ) {
            $content = Encode( $href->{'cont'} );
        }
        $global_return_helper .= $content;
    }

    sub prepareDefines {
        my $href       = shift;
        my $colFeatRef = shift;
        my $return     = ();
        foreach my $feature ( sort( keys %$href ) ) {
            if (   $feature eq "Name"
                or $feature eq "name"
                or $feature eq "NAME"
                or $feature eq "NAME_FEAT" )
            {

                #ignore ( impement xor)
            }
            elsif ( $feature eq uc $feature ) {
                $return .= "#define $feature $href->{$feature}\n"
                  if ( $feature =~ /_FEAT$/ );
            }
            elsif ( $feature eq "abbrevphys" ) {
                if ( $href->{$feature} eq "t" ) {
                    $return .= "#define TSENS_FEAT 1\n";
                    $return .= "#define PSENS_FEAT 0\n";
                    $return .= "#define RSENS_FEAT 0\n";
                    $return .= "#define RACTSENS_FEAT 0\n";
                    $return .= "#define AGSENS_FEAT 0\n";
                    $return .= "#define CNDSENS_FEAT 0\n";
                    $return .= "#define CURRSENS_FEAT 0\n";
                    $return .= "#define STACTSENS_FEAT 0\n";
                    $return .= "#define SPDSENS_FEAT 0\n";
                    $return .= "#define VOLTSENS_FEAT 0\n";
                }
                elsif ( $href->{$feature} eq "p" ) {
                    $return .= "#define TSENS_FEAT 0\n";
                    $return .= "#define PSENS_FEAT 1\n";
                    $return .= "#define RSENS_FEAT 0\n";
                    $return .= "#define RACTSENS_FEAT 0\n";
                    $return .= "#define AGSENS_FEAT 0\n";
                    $return .= "#define CNDSENS_FEAT 0\n";
                    $return .= "#define CURRSENS_FEAT 0\n";
                    $return .= "#define STACTSENS_FEAT 0\n";
                    $return .= "#define SPDSENS_FEAT 0\n";
                    $return .= "#define VOLTSENS_FEAT 0\n";
                }
                elsif ( $href->{$feature} eq "r" ) {
                    $return .= "#define TSENS_FEAT 0\n";
                    $return .= "#define PSENS_FEAT 0\n";
                    $return .= "#define RSENS_FEAT 1\n";
                    $return .= "#define RACTSENS_FEAT 0\n";
                    $return .= "#define AGSENS_FEAT 0\n";
                    $return .= "#define CNDSENS_FEAT 0\n";
                    $return .= "#define CURRSENS_FEAT 0\n";
                    $return .= "#define STACTSENS_FEAT 0\n";
                    $return .= "#define SPDSENS_FEAT 0\n";
                    $return .= "#define VOLTSENS_FEAT 0\n";

                }
                elsif ( $href->{$feature} eq "rAct" ) {
                    $return .= "#define TSENS_FEAT 0\n";
                    $return .= "#define PSENS_FEAT 0\n";
                    $return .= "#define RSENS_FEAT 0\n";
                    $return .= "#define RACTSENS_FEAT 1\n";
                    $return .= "#define AGSENS_FEAT 0\n";
                    $return .= "#define CNDSENS_FEAT 0\n";
                    $return .= "#define CURRSENS_FEAT 0\n";
                    $return .= "#define STACTSENS_FEAT 0\n";
                    $return .= "#define SPDSENS_FEAT 0\n";
                    $return .= "#define VOLTSENS_FEAT 0\n";
                }
                elsif ( $href->{$feature} eq "ag" ) {
                    $return .= "#define TSENS_FEAT 0\n";
                    $return .= "#define PSENS_FEAT 0\n";
                    $return .= "#define RSENS_FEAT 0\n";
                    $return .= "#define RACTSENS_FEAT 0\n";
                    $return .= "#define AGSENS_FEAT 1\n";
                    $return .= "#define CNDSENS_FEAT 0\n";
                    $return .= "#define CURRSENS_FEAT 0\n";
                    $return .= "#define STACTSENS_FEAT 0\n";
                    $return .= "#define SPDSENS_FEAT 0\n";
                    $return .= "#define VOLTSENS_FEAT 0\n";
                }
                elsif ( $href->{$feature} eq "cnd" ) {
                    $return .= "#define TSENS_FEAT 0\n";
                    $return .= "#define PSENS_FEAT 0\n";
                    $return .= "#define RSENS_FEAT 0\n";
                    $return .= "#define RACTSENS_FEAT 0\n";
                    $return .= "#define AGSENS_FEAT 0\n";
                    $return .= "#define CNDSENS_FEAT 1\n";
                    $return .= "#define CURRSENS_FEAT 0\n";
                    $return .= "#define STACTSENS_FEAT 0\n";
                    $return .= "#define SPDSENS_FEAT 0\n";
                    $return .= "#define VOLTSENS_FEAT 0\n";
                }
                elsif ( $href->{$feature} eq "iAct" ) {
                    $return .= "#define TSENS_FEAT 0\n";
                    $return .= "#define PSENS_FEAT 0\n";
                    $return .= "#define RSENS_FEAT 0\n";
                    $return .= "#define RACTSENS_FEAT 0\n";
                    $return .= "#define AGSENS_FEAT 0\n";
                    $return .= "#define CNDSENS_FEAT 0\n";
                    $return .= "#define CURRSENS_FEAT 1\n";
                    $return .= "#define STACTSENS_FEAT 0\n";
                    $return .= "#define SPDSENS_FEAT 0\n";
                    $return .= "#define VOLTSENS_FEAT 0\n";
                }
                elsif ( $href->{$feature} eq "stAct" ) {
                    $return .= "#define TSENS_FEAT 0\n";
                    $return .= "#define PSENS_FEAT 0\n";
                    $return .= "#define RSENS_FEAT 0\n";
                    $return .= "#define RACTSENS_FEAT 0\n";
                    $return .= "#define AGSENS_FEAT 0\n";
                    $return .= "#define CNDSENS_FEAT 0\n";
                    $return .= "#define CURRSENS_FEAT 0\n";
                    $return .= "#define STACTSENS_FEAT 1\n";
                    $return .= "#define SPDSENS_FEAT 0\n";
                    $return .= "#define VOLTSENS_FEAT 0\n";
                }
                elsif ( $href->{$feature} eq "nAct" ) {
                    $return .= "#define TSENS_FEAT 0\n";
                    $return .= "#define PSENS_FEAT 0\n";
                    $return .= "#define RSENS_FEAT 0\n";
                    $return .= "#define RACTSENS_FEAT 0\n";
                    $return .= "#define AGSENS_FEAT 0\n";
                    $return .= "#define CNDSENS_FEAT 0\n";
                    $return .= "#define CURRSENS_FEAT 0\n";
                    $return .= "#define STACTSENS_FEAT 0\n";
                    $return .= "#define SPDSENS_FEAT 1\n";
                    $return .= "#define VOLTSENS_FEAT 0\n";
                }
                elsif ( $href->{$feature} eq "u" ) {
                    $return .= "#define TSENS_FEAT 0\n";
                    $return .= "#define PSENS_FEAT 0\n";
                    $return .= "#define RSENS_FEAT 0\n";
                    $return .= "#define RACTSENS_FEAT 0\n";
                    $return .= "#define AGSENS_FEAT 0\n";
                    $return .= "#define CNDSENS_FEAT 0\n";
                    $return .= "#define CURRSENS_FEAT 0\n";
                    $return .= "#define STACTSENS_FEAT 0\n";
                    $return .= "#define SPDSENS_FEAT 0\n";
                    $return .= "#define VOLTSENS_FEAT 1\n";
                }
            }
        }
        $return .= "\n";
        foreach my $feature ( sort( keys %$colFeatRef ) ) {
            if (   $feature ne "COL_NAME_FEAT"
                || $feature ne "COL_TWINFLOW_FEAT" )
            {
                $return .= "#define $feature $colFeatRef->{$feature}\n";
            }
        }
        return $return;
    }

    sub newElement {
        my $href           = shift;
        my $featureList    = shift;
        my $whoami         = shift;
        my $externSysconds = shift;
        my $rtref          = shift;
        my $name .= $whoami . "_NAME";
        my $config = newEmptyConfig($featureList);
        $config->{Name} = getContent( $href, $name );
        $config->{NAME} = uc getContent( $href, $name );
        $config->{name} = lc getContent( $href, $name );

        if ( exists $$rtref{abbrevphys} ) {
            $config->{abbrevphys} = lc $$rtref{abbrevphys};
            if ( $config->{abbrevphys} eq "t" ) {
                $config->{compu_method_floatphys}     = "RBPtCel_t_1p0_1";
                $config->{compu_method_floatgradphys} = "RBPtCel_dt_1p0_1";
                $config->{compu_method_floatrmpphys}  = "RBPtCel_dt_1p0_1";
                $config->{compu_method_floatdiffphys} = "RBPtCel_t_1p0_1";
            }
            elsif ( $config->{abbrevphys} eq "p" ) {
                $config->{compu_method_floatphys}     = "RBPtCel_p_1p0_4";
                $config->{compu_method_floatgradphys} = "RBPtCel_dp_1p0_1";
                $config->{compu_method_floatrmpphys}  = "RBPtCel_dp_1p0_1";
                $config->{compu_method_floatdiffphys} = "RBPtCel_p_1p0_4";
            }
            elsif ( $config->{abbrevphys} eq "r" ) {
                $config->{compu_method_floatphys}     = "RBPtCel_Perc_1p0_1";
                $config->{compu_method_floatgradphys} = "RBPtCel_fac_1p0_8";
                $config->{compu_method_floatrmpphys}  = "RBPtCel_fac_1p0_8";
                $config->{compu_method_floatdiffphys} = "RBPtCel_Perc_1p0_1";
            }
            elsif ( $config->{abbrevphys} eq "ract" ) {
                $config->{abbrevphys}                 = "rAct";
                $config->{compu_method_floatphys}     = "RBPtCel_Perc_1p0_1";
                $config->{compu_method_floatgradphys} = "RBPtCel_fac_1p0_8";
                $config->{compu_method_floatrmpphys}  = "RBPtCel_fac_1p0_8";
                $config->{compu_method_floatdiffphys} = "RBPtCel_Perc_1p0_1";
            }
            elsif ( $config->{abbrevphys} eq "ag" ) {
                $config->{compu_method_floatphys}     = "RBPtCel_ag_1p0_2";
                $config->{compu_method_floatgradphys} = "RBPtCel_om_1p0_1";
                $config->{compu_method_floatrmpphys}  = "RBPtCel_om_1p0_1";
                $config->{compu_method_floatdiffphys} = "RBPtCel_ag_1p0_2";
            }
            elsif ( $config->{abbrevphys} eq "u" ) {
                $config->{compu_method_floatphys}     = "RBPtCel_u_1p0_1";
                $config->{compu_method_floatgradphys} = "RBPtCel_du_1p0_1";
                $config->{compu_method_floatrmpphys}  = "RBPtCel_du_1p0_1";
                $config->{compu_method_floatdiffphys} = "RBPtCel_u_1p0_1";
            }
            elsif ( $config->{abbrevphys} eq "cnd" ) {
                $config->{compu_method_floatphys}     = "RBPtCel_cnd_1p0_1";
                $config->{compu_method_floatgradphys} = "RBPtCel_dcnd_1p0_1";
                $config->{compu_method_floatrmpphys}  = "RBPtCel_dcnd_1p0_1";
                $config->{compu_method_floatdiffphys} = "RBPtCel_cnd_1p0_1";
            }
            elsif ( $config->{abbrevphys} eq "iact" ) {
                $config->{abbrevphys} = "iAct";
            }
            elsif ( $config->{abbrevphys} eq "stact" ) {
                $config->{abbrevphys} = "stAct";
            }
            elsif ( $config->{abbrevphys} eq "nact" ) {
                $config->{abbrevphys} = "nAct";
            }
            elsif ( $config->{abbrevphys} eq "u" ) {
                $config->{abbrevphys} = "u";
            }
            $config->{compu_method_phys}     = $$rtref{compu_method_phys};
            $config->{compu_method_gradphys} = $$rtref{compu_method_gradphys};
            $config->{compu_method_rmpphys}  = $$rtref{compu_method_rmpphys};
            $config->{compu_method_diffphys} = $$rtref{compu_method_diffphys};
        }
        if ( setConfiguration( $config, $href, $whoami ) != 1 ) {
            conf_process::Exit("configuration wrong, check console");
        }
        $config = setExternalSyscond( $config, $externSysconds );
        return $config;
    }

    sub getContent {
        my $href = shift;
        my $elem = shift;
        return $$href{$elem}->{content};
    }

    sub setExternalSyscond {
        my $config         = shift;
        my $externSysconds = shift;
        $config = mergeHash( $config, $externSysconds );
        return $config;
    }

    sub setConfiguration {
        my $cref               = shift;
        my $href               = shift;
        my $whoami             = shift;
        my @featuresConfigured = ();
        my $fl                 = $whoami . "_FEATURELIST";
        my $f                  = $whoami . "_FEATURE";
        foreach my $href ( @{ $href->{$fl}->{$f} } ) {
            push @featuresConfigured, $href->{content};
            push @featuresConfigured, '1';
        }
        my $fv = $whoami . '_FEATUREVALUES';
        foreach my $key ( keys %{ $href->{$fv} } ) {
            if ( $key =~ /^DELIB_/ ) {
                push @featuresConfigured, $key;
                push @featuresConfigured, $href->{$fv}->{$key}->{content};
            }
        }
        my %featuresConfigured = (@featuresConfigured);
        my @features           = keys %featuresConfigured;
        foreach my $feature (@features) {
            if ( exists $cref->{$feature} ) {
                $cref->{$feature} = $featuresConfigured{$feature};
                delete $featuresConfigured{$feature};
            }
            else {
                my $name = $whoami . "_NAME";
                print "Feature: $feature not found in $whoami for element $href->{$name}->{content}, please check spelling";
                return 0;
            }
        }
        return 1;
    }

    sub newEmptyConfig {
        my $featureList = shift;
        my $href;
        foreach my $feature ( @{$featureList} ) {
            $href->{$feature} = "0";
        }
        return $href;
    }

    # sub lineCleaner
    #
    # This function deletes heading and trailing whitespaces and newlines
    #
    #	@param	line to clean
    # 	@return line
    #
    sub lineCleaner {
        my $temp_line_ = $_[0];
        $temp_line_ =~ s/\n//g;
        $temp_line_ =~ s/\s+$//;
        $temp_line_ =~ s/^[\s\t]+//;
        chomp $temp_line_;
        return $temp_line_;
    }

    sub Encode {

        # formal parameters
        my $textToConvert = shift;
        return "" if ( $textToConvert eq "" );
        $textToConvert =~ s{&}{&amp;}g;
        $textToConvert =~ s{<}{&lt;}g;
        $textToConvert =~ s{>}{&gt;}g;
        $textToConvert =~ s{'}{&apos;}g;
        $textToConvert =~ s{"}{&quot;}g;
        return $textToConvert;
    }

    sub pushEEP {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                last if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    if ( $subelem eq 'EEP_BLOCK_PROPERTIES' ) {
                        my $EEP_props = delib_glbscripts_support::getEEPPropConfig( $elem, $whoami, $confFileRef );
                        conf_process::Push( uc $whoami, [ "EEP", "EEP_BLOCK_PROPERTIES" ], [$EEP_props] )
                          if $EEP_props ne "null";
                    }
                    elsif ( $subelem eq 'EEP_BLOCK_CONTENTS' ) {
                        my $EEP_cont = delib_glbscripts_support::getEEPCont( $elem, $whoami, $confFileRef );
                        conf_process::Push( uc $whoami, [ "EEP", "EEP_BLOCK_CONTENTS" ], [$EEP_cont] )
                          if $EEP_cont ne "null";
                    }
                }
            }
        }
    }

    sub evalCond {
        my $condition = shift;
        my $return    = 0;
        if ( defined $condition ) {
            if ( defined eval($condition) ) {
                $return = eval($condition);
                if ( $condition eq "null" ) {
                    $return = 1;
                }
                return "true" if $return == 1;
                return "false";
            }
        }
        return "false";
    }

    sub getEEPPropConfig {
        my $ref                  = shift;
        my $eep_block_name       = "";
        my $eep_block_desc       = "";
        my $eep_mem_name         = "";
        my $eep_security_level   = "";
        my $eep_read_permission  = "";
        my $eep_write_permission = "";
        my $eep_error_healing    = "NO";
        my $eep_block_in_ram     = "";
        my $eep_writeback_moment = "";
        my $eep_checksum         = "";
        my $eep_migration_values = "";
        my $eep_migration        = "";
        my $eep_callback_func    = "";
        my $eep_history          = "";
        my $eep_firstinit_values = "";
        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                if ( &evalCond($condition) eq "false" ) {
                    return "null";
                }
            }
            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'EEP_BLOCK_NAME' ) {
                        $eep_block_name = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'EEP_BLOCK_DESC' ) {
                        $eep_block_desc = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'EEP_MEM_NAME' ) {
                        $eep_mem_name = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'EEP_SECURITY_LEVEL' ) {
                        $eep_security_level = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'EEP_READ_PERMISSION' ) {
                        $eep_read_permission = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'EEP_WRITE_PERMISSION' ) {
                        $eep_write_permission = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'EEP_RAM' ) {
                        foreach my $elem (@array) {
                            if ( ref($elem) eq 'ARRAY' ) {
                                my @array = @$elem;
                                foreach my $elem (@array) {
                                    if ( $elem eq 'EEP_BLOCK_IN_RAM' ) {
                                        $eep_block_in_ram = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_CHECKSUM' ) {
                                        $eep_checksum = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_WRITEBACK_MOMENT' ) {
                                        $eep_writeback_moment = resolveCont( $array[1] );
                                    }
                                    else {
                                        if (   $elem =~ /HASH/
                                            || $elem =~ /ARRAY/ )
                                        {

                                            #ignore
                                        }
                                        else {
                                            conf_process::Log("nunknown EEP_RAM element: $elem \n");
                                        }
                                    }
                                }
                            }
                        }
                    }
                    elsif ( $elem eq 'EEP_INITS' ) {
                        foreach my $elem (@array) {
                            if ( ref($elem) eq 'ARRAY' ) {
                                my @array = @$elem;
                                foreach my $elem (@array) {
                                    if ( $elem eq 'EEP_FIRSTINIT_VALUES' ) {
                                        $eep_firstinit_values = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_HISTORY' ) {
                                        $eep_history = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_MIGRATION' ) {
                                        $eep_migration = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_MIGRATION_VALUES' ) {
                                        $eep_migration_values = resolveCont( $array[1] );
                                    }
                                    else {
                                        if (   $elem =~ /HASH/
                                            || $elem =~ /ARRAY/ )
                                        {

                                            #ignore
                                        }
                                        else {
                                            conf_process::Log("unknown EEP_INIT element: $elem\n");
                                        }
                                    }
                                }
                            }
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown element: $elem\n");
                        }
                    }
                }
            }
        }
        return {
            'EEP_BLOCK_NAME'       => { 'content' => $eep_block_name },
            'EEP_BLOCK_DESC'       => { 'content' => $eep_block_desc },
            'EEP_MEM_NAME'         => { 'content' => $eep_mem_name },
            'EEP_SECURITY_LEVEL'   => { 'content' => $eep_security_level },
            'EEP_READ_PERMISSION'  => { 'content' => $eep_read_permission },
            'EEP_WRITE_PERMISSION' => { 'content' => $eep_write_permission },
            'EEP_ERROR_HEALING'    => { 'content' => $eep_error_healing },
            'EEP_RAM'              => {
                'EEP_BLOCK_IN_RAM'     => { 'content' => $eep_block_in_ram },
                'EEP_WRITEBACK_MOMENT' => { 'content' => $eep_writeback_moment },
                'EEP_CHECKSUM'         => { 'content' => $eep_checksum },
            },
            'EEP_INITS' => {
                'EEP_MIGRATION_VALUES' => { 'content' => $eep_migration_values },
                'EEP_MIGRATION'        => { 'content' => $eep_migration },
                'EEP_CALLBACK_FUNC'    => { 'content' => $eep_callback_func },
                'EEP_HISTORY'          => { 'content' => $eep_history },
                'EEP_FIRSTINIT_VALUES' => { 'content' => $eep_firstinit_values }
            },
        };
    }

    sub getEEPCont {
        my $ref                = shift;
        my $eep_block_name     = "";
        my $eep_array_column   = "";
        my $eep_replace_list   = "";
        my $eep_firstinit_list = "";
        my $eep_element_name   = "";
        my $eep_element_desc   = "";
        my $eep_array_row      = "";
        my $eep_data_type      = "";
        my @EEP_BLOCK_ELEMENTS;

        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                if ( &evalCond($condition) eq "false" ) {
                    return "null";
                }
            }
            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'EEP_BLOCK_NAME' ) {
                        $eep_block_name = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'EEP_BLOCK_ELEMENT' ) {
                        foreach my $elem (@array) {
                            if ( ref($elem) eq 'ARRAY' ) {
                                my @array = @$elem;
                                foreach my $elem (@array) {
                                    if ( $elem eq 'EEP_ELEMENT_NAME' ) {
                                        $eep_element_name = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_ELEMENT_DESC' ) {
                                        $eep_element_desc = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_DATA_TYPE' ) {
                                        $eep_data_type = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_ARRAY_COLUMN' ) {
                                        $eep_array_column = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_ARRAY_ROW' ) {
                                        $eep_array_row = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_REPLACE_LIST' ) {
                                        $eep_replace_list = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'EEP_FIRSTINIT_LIST' ) {
                                        $eep_firstinit_list = resolveCont( $array[1] );
                                    }
                                    else {
                                        if (   $elem =~ /HASH/
                                            || $elem =~ /ARRAY/ )
                                        {

                                            #ignore
                                        }
                                        else {
                                            conf_process::Log("unknown eep element: $elem\n");
                                        }
                                    }
                                }
                            }
                        }
                        push @EEP_BLOCK_ELEMENTS,
                          {
                            'EEP_ARRAY_COLUMN'   => { 'content' => $eep_array_column },
                            'EEP_REPLACE_LIST'   => { 'content' => $eep_replace_list },
                            'EEP_ELEMENT_NAME'   => { 'content' => $eep_element_name },
                            'EEP_FIRSTINIT_LIST' => { 'content' => $eep_firstinit_list },
                            'EEP_ELEMENT_DESC'   => { 'content' => $eep_element_desc },
                            'EEP_ARRAY_ROW'      => { 'content' => $eep_array_row },
                            'EEP_DATA_TYPE'      => { 'content' => $eep_data_type }
                          };
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown eeb block element: $elem\n");

                        }
                    }
                }
            }
        }
        return {
            'EEP_BLOCK_NAME'    => { 'content' => $eep_block_name, },
            'EEP_BLOCK_ELEMENT' => [@EEP_BLOCK_ELEMENTS]
        };
    }

    sub pushDSM {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                last if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    elsif ( $subelem eq 'DSM_DFC' ) {
                        my $DSM_DFC = delib_glbscripts_support::getDSM_DFC( $elem, $confFileRef, $whoami );

                        conf_process::Push( uc $whoami, [ "DSM", $subelem ], [$DSM_DFC] )
                          if $DSM_DFC ne "null";
                    }
                    elsif ( $subelem eq 'DSM_FID' ) {
                        my $DSM_FID = delib_glbscripts_support::getDSM_FID( $elem, $confFileRef, $whoami );
                        conf_process::Push( uc $whoami, [ "DSM", $subelem ], [$DSM_FID] )
                          if $DSM_FID ne "null";
                    }
                    elsif ( $subelem eq 'DSM_DSQ' ) {
                        my $DSM_DSQ = delib_glbscripts_support::getDSM_DSQ( $elem, $confFileRef, $whoami );
                        conf_process::Push( uc $whoami, [ "DSM", $subelem ], [$DSM_DSQ] )
                          if $DSM_DSQ ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {

                            conf_process::Log("unknown DSM element: $subelem\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub pushDSM_XDI {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        my $name        = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                last if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    elsif ( $subelem eq 'DSM_XDI_DFC' ) {

                        my $DSM_XDI_DFC = delib_glbscripts_support::getDSM_XDI_DFC( $elem, $confFileRef, $whoami, $name );

                        conf_process::Push( uc $whoami, [ "DSM_XDI", $subelem ], [$DSM_XDI_DFC] )
                          if $DSM_XDI_DFC ne "null";
                    }
                    elsif ( $subelem eq 'DSM_XDI_FID' ) {
                        my $DSM_XDI_FID = delib_glbscripts_support::getDSM_XDI_FID( $elem, $confFileRef, $whoami, $name );
                        conf_process::Push( uc $whoami, [ "DSM_XDI", $subelem ], [$DSM_XDI_FID] )
                          if $DSM_XDI_FID ne "null";
                    }
                    elsif ( $subelem eq 'DSM_XDI_DSQ' ) {
                        my $DSM_XDI_DSQ = delib_glbscripts_support::getDSM_XDI_DSQ( $elem, $confFileRef, $whoami, $name );

                        conf_process::Push( uc $whoami, [ "DSM_XDI", $subelem ], [$DSM_XDI_DSQ] )
                          if $DSM_XDI_DSQ ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {
                            conf_process::Log("unknown dsm xdi element: $subelem\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub pushDIAXDI {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        my $name        = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                last if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    elsif ( $subelem eq 'DIAXDI_ATS_INTERVENTIONS' ) {
                        my $DIAXDI_ATS_INTERVENTIONS = delib_glbscripts_support::getDIAXDI_ATS_INTERVENTIONS( $elem, $whoami, $confFileRef, $name );

                        conf_process::Push( uc $whoami, [ "DIAXDI", "DIAXDI_ATS_INTERVENTIONS", 'DIAXDI_ATS_INTERVENTION' ], $DIAXDI_ATS_INTERVENTIONS )

                          if $DIAXDI_ATS_INTERVENTIONS ne "null";

                    }
                    elsif ( $subelem eq 'DIAXDI_FUNCTION_TESTS' ) {
                        my $DIAXDI_FUNCTION_TESTS = delib_glbscripts_support::getDIAXDI_FUNCTION_TESTS($elem);

                        conf_process::Push( uc $whoami, [ "DIAXDI", $subelem, "DIAXDI_FUNCTION_TESTS_ETC", "DIAXDI_ETC" ], $DIAXDI_FUNCTION_TESTS )

                          if $DIAXDI_FUNCTION_TESTS ne "null";

                    }
                    elsif ( $subelem eq 'DIAXDI_AVS' ) {
                        my $DIAXDI_AVS = delib_glbscripts_support::getDIAXDI_AVS($elem);

                        conf_process::Push( uc $whoami, [ "DIAXDI", $subelem, "DIAXDI_AVS_ELEMENT" ], $DIAXDI_AVS )
                          if $DIAXDI_AVS ne "null";

                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {
                            conf_process::Log("unknown DIAXDI element: $subelem\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub getDIAXDI_AVS {
        my $ref = shift;
        my %DIAXDI_AVS;
        my %DIAXDI_AVS_ELEMENT = ();
        my @DIAXDI_AVS_ELEMENTS;
        my @array     = @$ref;
        my $condition = "";
        my $head      = shift @array;
        if ( ref $array[0] eq 'HASH' ) {

            if ( exists $array[0]->{Cond} ) {
                $condition = $array[0]->{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
                shift @array;
            }
        }
        foreach my $elem (@array) {
            my @array = @$elem;
            my $head  = shift @array;
            if ( $head eq 'DIAXDI_AVS_ELEMENT' ) {
                foreach my $elem (@array) {
                    if ( ref $elem eq 'HASH' ) {
                        if ( exists $elem->{Cond} ) {
                            $condition = $elem->{Cond};
                            return "null"
                              if ( &evalCond($condition) eq "false" );
                        }
                    }
                    else {
                        my @array = @$elem;
                        my $head  = shift @array;
                        my %DIAXDI_AVS_SPEC;
                        if ( $head eq 'DIAXDI_AVS_ELEMENT_NAME' ) {
                            $DIAXDI_AVS_ELEMENT{DIAXDI_AVS_ELEMENT_NAME} =
                              { content => resolveCont( $array[0] ) };
                        }
                        elsif ( $head eq 'DIAXDI_AVS_ABSTRACT_EN' ) {
                            $DIAXDI_AVS_ELEMENT{DIAXDI_AVS_ABSTRACT_EN} =
                              { content => resolveCont( $array[0] ) };
                        }
                        elsif ( $head eq 'DIAXDI_AVS_SPEC' ) {
                            my %DIAXDI_AVS_DATA_SPEC;
                            my %DIAXDI_AVS_ACCESS;
                            my %DIAXDI_AVS_STORAGE_PROPERTIES;
                            foreach my $elem (@array) {
                                my @array = @$elem;
                                my $head  = shift @array;
                                if ( $head eq 'DIAXDI_AVS_ACCESS' ) {
                                    foreach my $elem (@array) {
                                        my @array = @$elem;
                                        my $head  = shift @array;
                                        if ( $head eq 'DIAXDI_AVS_ACCESS_TYPE' ) {
                                            $DIAXDI_AVS_ACCESS{DIAXDI_AVS_ACCESS_TYPE} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_AVS_SET_FKT' ) {
                                            $DIAXDI_AVS_ACCESS{DIAXDI_AVS_SET_FKT} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_AVS_GET_FKT' ) {
                                            $DIAXDI_AVS_ACCESS{DIAXDI_AVS_GET_FKT} = { content => resolveCont( $array[0] ) };
                                        }
                                    }
                                }
                                elsif ( $head eq 'DIAXDI_AVS_STORAGE_PROPERTIES' ) {
                                    foreach my $elem (@array) {
                                        my @array = @$elem;
                                        my $head  = shift @array;
                                        if ( $head eq 'DIAXDI_AVS_NON_VOLATILE' ) {
                                            $DIAXDI_AVS_STORAGE_PROPERTIES{DIAXDI_AVS_NON_VOLATILE} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE' ) {
                                            $DIAXDI_AVS_STORAGE_PROPERTIES{DIAXDI_AVS_RESERVE_SPACE_FOR_VOLATILE} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_AVS_EEP' ) {
                                            my %DIAXDI_AVS_EEP;
                                            foreach my $elem (@array) {
                                                my @array = @$elem;
                                                my $head  = shift @array;
                                                if ( $head eq 'DIAXDI_AVS_WRITEBACK_POSTDRIVE' ) {
                                                    $DIAXDI_AVS_EEP{DIAXDI_AVS_WRITEBACK_POSTDRIVE} = { content => resolveCont( $array[0] ) };
                                                }
                                                elsif ( $head eq 'DIAXDI_AVS_FIRSTINIT_VALUES' ) {
                                                    $DIAXDI_AVS_EEP{DIAXDI_AVS_FIRSTINIT_VALUES} = { content => resolveCont( $array[0] ) };
                                                }

                                            }
                                            $DIAXDI_AVS_STORAGE_PROPERTIES{DIAXDI_AVS_EEP} = \%DIAXDI_AVS_EEP;
                                        }
                                    }
                                }
                                elsif ( $head eq 'DIAXDI_AVS_DATA_SPEC' ) {
                                    foreach my $elem (@array) {
                                        my @array = @$elem;
                                        my $head  = shift @array;
                                        if ( $head eq 'DIAXDI_AVS_DATA_TYPE' ) {
                                            $DIAXDI_AVS_DATA_SPEC{DIAXDI_AVS_DATA_TYPE} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_AVS_ARRAY_COLUMN' ) {
                                            $DIAXDI_AVS_DATA_SPEC{DIAXDI_AVS_ARRAY_COLUMN} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_AVS_ARRAY_ROW' ) {
                                            $DIAXDI_AVS_DATA_SPEC{DIAXDI_AVS_ARRAY_ROW} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_AVS_REPLACE_LIST' ) {
                                            $DIAXDI_AVS_DATA_SPEC{DIAXDI_AVS_REPLACE_LIST} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_AVS_FIRSTINIT_LIST' ) {
                                            $DIAXDI_AVS_DATA_SPEC{DIAXDI_AVS_FIRSTINIT_LIST} = { content => resolveCont( $array[0] ) };
                                        }
                                    }
                                }
                            }
                            $DIAXDI_AVS_SPEC{DIAXDI_AVS_ACCESS}             = \%DIAXDI_AVS_ACCESS;
                            $DIAXDI_AVS_SPEC{DIAXDI_AVS_STORAGE_PROPERTIES} = \%DIAXDI_AVS_STORAGE_PROPERTIES;
                            $DIAXDI_AVS_SPEC{DIAXDI_AVS_DATA_SPEC}          = \%DIAXDI_AVS_DATA_SPEC;
                        }
                        $DIAXDI_AVS_ELEMENT{DIAXDI_AVS_SPEC} = \%DIAXDI_AVS_SPEC;
                    }
                }
                push @DIAXDI_AVS_ELEMENTS, \%DIAXDI_AVS_ELEMENT;
                $DIAXDI_AVS{DIAXDI_AVS_ELEMENT} = \@DIAXDI_AVS_ELEMENTS;
            }
        }

        #return \%DIAXDI_AVS;
        return \@DIAXDI_AVS_ELEMENTS;
    }

    sub getDIAXDI_FUNCTION_TESTS {
        my $ref = shift;
        my $DESC;
        my $ELEMENT_NAME;
        my @array = @$ref;
        my $head  = shift @array;
        if ( $head eq 'DIAXDI_FUNCTION_TESTS' ) {
            my %DIAXDI_FUNCTION_TESTS;
            my @DIAXDI_ETC;
            my %ETC_HASH  = ();
            my $conresult = "true";
            foreach my $elem (@array) {
                my @array = @$elem;
                my $head  = shift @array;
                if ( $head eq 'DIAXDI_FUNCTION_TESTS_ETC' ) {
                    my %DIAXDI_FUNCTION_TESTS_ETC;
                    $DIAXDI_FUNCTION_TESTS_ETC{'content'} = '   ';
                    foreach my $elem (@array) {
                        my @array = @$elem;
                        my $head  = shift @array;
                        if ( $head eq 'DIAXDI_ETC' ) {
                            foreach my $elem (@array) {
                                if ( ref $elem eq 'HASH' ) {
                                    if ( exists $elem->{Cond} ) {
                                        my $condition = $$elem{Cond};
                                        $conresult = &evalCond($condition);
                                    }
                                }
                                elsif ( ref $elem eq 'ARRAY' ) {
                                    my @array = @$elem;
                                    my $head  = shift @array;
                                    if ( $head eq 'DIAXDI_ETC_NAME' ) {
                                        $ETC_HASH{DIAXDI_ETC_NAME} = { content => resolveCont( $array[0] ) };
                                    }
                                    if ( $head eq 'DIAXDI_ETC_ABSTRACT_EN' ) {
                                        $ETC_HASH{DIAXDI_ETC_ABSTRACT_EN} = { content => resolveCont( $array[0] ) };
                                    }
                                    if ( $head eq 'DIAXDI_ETC_SPECIFICATION' ) {
                                        my %DIAXDI_ETC_SPECIFICATION;
                                        $DIAXDI_ETC_SPECIFICATION{content} = '    ';
                                        my %ARG_HASH    = ();
                                        my %RETVAL_HASH = ();
                                        my @array       = @$elem;
                                        my $head        = shift @array;
                                        foreach my $elem (@array) {
                                            if ( ref $elem eq 'ARRAY' ) {
                                                my @array = @$elem;
                                                my $head  = shift @array;
                                                if ( $head eq 'DIAXDI_ETC_SPECIFICATION_USE_CASE' ) {
                                                    $DIAXDI_ETC_SPECIFICATION{'DIAXDI_ETC_SPECIFICATION_USE_CASE'} = { content => resolveCont( $array[0] ) };
                                                }
                                                elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_ARGUMENTS' ) {
                                                    my %DIAXDI_ETC_SPECIFICATION_ARGUMENTS = ();
                                                    $DIAXDI_ETC_SPECIFICATION_ARGUMENTS{content} = '    ';
                                                    my @array = @$elem;
                                                    my $head  = shift @array;
                                                    foreach my $elem (@array) {
                                                        my @array = @$elem;
                                                        my $head  = shift @array;
                                                        if ( $head eq "DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE" ) {
                                                            $DIAXDI_ETC_SPECIFICATION_ARGUMENTS{'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_BUFFERSIZE'} = { 'content' => $array[0]->{cont} };
                                                        }
                                                        elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT" ) {
                                                            my @argument_array = ();
                                                            foreach my $elem (@array) {
                                                                my @array = @$elem;
                                                                my $head  = shift @array;
                                                                if ( $head eq "DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_ABSTRACT_EN" ) {
                                                                    $ARG_HASH{'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_ABSTRACT_EN'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX" ) {
                                                                    $ARG_HASH{'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_IDX'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF" ) {
                                                                    my %DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF;
                                                                    $DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF{content} = '    ';
                                                                    foreach my $elem (@array) {
                                                                        my @array = @$elem;
                                                                        my $head  = shift @array;
                                                                        if ( $head eq "DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE" ) {
                                                                            $DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF{
                                                                                'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE'
                                                                            } = { 'content' => $array[0]->{cont} };
                                                                        }
                                                                        else {
                                                                            conf_process::Log("missing $head in DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF_MESSAGE\n");
                                                                        }
                                                                    }
                                                                    $ARG_HASH{DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF} = \%DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_VAR_REF;
                                                                }
                                                                elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW" ) {
                                                                    $ARG_HASH{'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_LOW'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER" ) {
                                                                    $ARG_HASH{'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT_LIMIT_UPPER'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                else {
                                                                    conf_process::Log("missing $head at DIAXDI_ETC_SPECIFICATION_ARGUMENTS\n");
                                                                }
                                                            }
                                                            my $arginvelem = dclone( \%ARG_HASH );
                                                            push
                                                              @argument_array,
                                                              $arginvelem;
                                                            $DIAXDI_ETC_SPECIFICATION_ARGUMENTS{'DIAXDI_ETC_SPECIFICATION_ARGUMENTS_SPEC_ARGUMENT'} = \@argument_array;
                                                        }
                                                    }
                                                    $DIAXDI_ETC_SPECIFICATION{'DIAXDI_ETC_SPECIFICATION_ARGUMENTS'} = \%DIAXDI_ETC_SPECIFICATION_ARGUMENTS;
                                                }
                                                elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_RETURNVALUES' ) {
                                                    my %DIAXDI_ETC_SPECIFICATION_RETURNVALUES = ();
                                                    $DIAXDI_ETC_SPECIFICATION_RETURNVALUES{'content'} = '   ';
                                                    my @array = @$elem;
                                                    my $head  = shift @array;
                                                    foreach my $elem (@array) {
                                                        my @array = @$elem;
                                                        my $head  = shift @array;
                                                        if ( $head eq "DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE" ) {
                                                            $DIAXDI_ETC_SPECIFICATION_RETURNVALUES{'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_BUFFERSIZE'} = { 'content' => $array[0]->{cont} };
                                                        }
                                                        elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL" ) {
                                                            my @argument_array1 = ();
                                                            foreach my $elem (@array) {
                                                                my @array = @$elem;
                                                                my $head  = shift @array;
                                                                if ( $head eq "DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_ABSTRACT_EN" ) {
                                                                    $RETVAL_HASH{'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_ABSTRACT_EN'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX" ) {
                                                                    $RETVAL_HASH{'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_IDX'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF" ) {
                                                                    $RETVAL_HASH{'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_VAR_REF'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_LOW" ) {
                                                                    $RETVAL_HASH{'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_LOW'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_UPPER" ) {
                                                                    $RETVAL_HASH{'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_LIMIT_UPPER'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                elsif ( $head eq "DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM" ) {
                                                                    $RETVAL_HASH{'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL_DATASET_NUM'} = { 'content' => $array[0]->{cont} };
                                                                }
                                                                else {
                                                                    conf_process::Log("missing $head at DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL\n");
                                                                }
                                                            }
                                                            my $retvalinvelem = dclone( \%RETVAL_HASH );
                                                            push
                                                              @argument_array1,
                                                              $retvalinvelem;
                                                            $DIAXDI_ETC_SPECIFICATION_RETURNVALUES{'DIAXDI_ETC_SPECIFICATION_RETURNVALUES_SPEC_RETVAL'} = \@argument_array1;
                                                        }
                                                    }
                                                    $DIAXDI_ETC_SPECIFICATION{'DIAXDI_ETC_SPECIFICATION_RETURNVALUES'} = \%DIAXDI_ETC_SPECIFICATION_RETURNVALUES;
                                                }
                                                elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS' ) {
                                                    my %DIAXDI_ETC_SPECIFICATION_FUNCTIONS;
                                                    $DIAXDI_ETC_SPECIFICATION_FUNCTIONS{'content'} = '   ';
                                                    my @array = @$elem;
                                                    my $head  = shift @array;
                                                    foreach my $elem (@array) {
                                                        my @array = @$elem;
                                                        my $head  = shift @array;
                                                        if ( $head eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_START' ) {
                                                            $DIAXDI_ETC_SPECIFICATION_FUNCTIONS{DIAXDI_ETC_SPECIFICATION_FUNCTIONS_START} = { content => resolveCont( $array[0] ) };
                                                        }
                                                        elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STOP' ) {
                                                            $DIAXDI_ETC_SPECIFICATION_FUNCTIONS{DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STOP} = { content => resolveCont( $array[0] ) };
                                                        }
                                                        elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STATUS' ) {
                                                            $DIAXDI_ETC_SPECIFICATION_FUNCTIONS{DIAXDI_ETC_SPECIFICATION_FUNCTIONS_STATUS} = { content => resolveCont( $array[0] ) };
                                                        }
                                                        elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_FUNCTIONS_GETABORT' ) {
                                                            $DIAXDI_ETC_SPECIFICATION_FUNCTIONS{DIAXDI_ETC_SPECIFICATION_FUNCTIONS_GETABORT} = { content => resolveCont( $array[0] ) };
                                                        }
                                                        else {
                                                            conf_process::Log("missing $head at DIAXDI_ETC_SPECIFICATION_FUNCTIONS\n");
                                                        }
                                                    }
                                                    $DIAXDI_ETC_SPECIFICATION{'DIAXDI_ETC_SPECIFICATION_FUNCTIONS'} = \%DIAXDI_ETC_SPECIFICATION_FUNCTIONS;
                                                }
                                                elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_LOCKING_LIST' ) {
                                                    my %DIAXDI_ETC_SPECIFICATION_LOCKING_LIST;
                                                    $DIAXDI_ETC_SPECIFICATION_LOCKING_LIST{'content'} = '   ';
                                                    my @array = @$elem;
                                                    my $head  = shift @array;
                                                    foreach my $elem (@array) {
                                                        my @array = @$elem;
                                                        my $head  = shift @array;
                                                        if ( $head eq 'DIAXDI_ETC_SPECIFICATION_LOCKING_LIST_TEST_SHORTNAME' ) {
                                                            $DIAXDI_ETC_SPECIFICATION_LOCKING_LIST{DIAXDI_ETC_SPECIFICATION_LOCKING_LIST_TEST_SHORTNAME} = [
                                                                {
                                                                    content => resolveCont( $array[0] )
                                                                }
                                                            ];
                                                        }
                                                        else {
                                                            conf_process::Log("missing $head at DIAXDI_ETC_SPECIFICATION_LOCKING_LIST\n");

                                                        }
                                                    }
                                                    $DIAXDI_ETC_SPECIFICATION{'DIAXDI_ETC_SPECIFICATION_LOCKING_LIST'} = \%DIAXDI_ETC_SPECIFICATION_LOCKING_LIST;
                                                }
                                                elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS' ) {
                                                    my %DIAXDI_ETC_SPECIFICATION_ABORTREASONS;
                                                    $DIAXDI_ETC_SPECIFICATION_ABORTREASONS{'content'} = '   ';
                                                    my @array = @$elem;
                                                    my $head  = shift @array;
                                                    my @DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON;
                                                    foreach my $elem (@array) {
                                                        if ( ref $elem eq 'ARRAY' ) {
                                                            my @array = @$elem;
                                                            my $head  = shift @array;
                                                            if ( $head eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON' ) {
                                                                my %REASON;
                                                                $REASON{'content'} = '   ';
                                                                foreach my $elem (@array) {
                                                                    my @array = @$elem;
                                                                    my $head  = shift @array;
                                                                    if ( $head eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_SHORTNAME' ) {
                                                                        $REASON{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_SHORTNAME} = { content => resolveCont( $array[0] ) };
                                                                    }
                                                                    elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ABSTRACT_EN' ) {
                                                                        $REASON{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ABSTRACT_EN} = { content => resolveCont( $array[0] ) };
                                                                    }
                                                                    elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT' ) {
                                                                        $REASON{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_ISBIT} = { content => resolveCont( $array[0] ) };
                                                                    }
                                                                    elsif ( $head eq 'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS' ) {
                                                                        $REASON{DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON_BITPOS} = { content => resolveCont( $array[0] ) };
                                                                    }
                                                                }
                                                                push
                                                                  @DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON,
                                                                  \%REASON;
                                                            }
                                                            else {
                                                                conf_process::Log("missing $head at DIAXDI_ETC_SPECIFICATION_ABORTREASONS\n");

                                                            }
                                                        }
                                                    }
                                                    $DIAXDI_ETC_SPECIFICATION_ABORTREASONS{'DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON'} = \@DIAXDI_ETC_SPECIFICATION_ABORTREASONS_REASON;
                                                    $DIAXDI_ETC_SPECIFICATION{'DIAXDI_ETC_SPECIFICATION_ABORTREASONS'}                     = \%DIAXDI_ETC_SPECIFICATION_ABORTREASONS;
                                                }
                                                else {
                                                    conf_process::Log("missing $head at DIAXDI_ETC_SPECIFICATION\n");

                                                }
                                            }
                                        }
                                        $ETC_HASH{DIAXDI_ETC_SPECIFICATION} = \%DIAXDI_ETC_SPECIFICATION;
                                    }
                                }
                            }    # end foreach
                        }
                        if ( $conresult eq "true" ) {
                            my $etcinvelem = dclone( \%ETC_HASH );
                            push @DIAXDI_ETC, $etcinvelem;
                            $DIAXDI_FUNCTION_TESTS_ETC{'DIAXDI_ETC'} = \@DIAXDI_ETC;
                        }
                    }    #foreach
                    $DIAXDI_FUNCTION_TESTS{'DIAXDI_FUNCTION_TESTS_ETC'} = \%DIAXDI_FUNCTION_TESTS_ETC;
                }
            }
            return "null" if ( @DIAXDI_ETC eq 0 );
            return \@DIAXDI_ETC;
        }
    }

    sub getDIAXDI_ATS_INTERVENTIONS {
        my $ref     = shift;
        my $whoami  = shift;
        my $fileRef = shift;
        my $name    = shift;
        if ($name) {
            $whoami = $name . "_" . $whoami;
        }
        else {
            ###todo why $name empty
            $name = "";
        }
        my $DESC;
        my $ELEMENT_NAME;
        my @array = @$ref;

        #skip first elem of Array because we know it is the string DIAXDI_ATS_INTERVENTIONS
        if ( $array[0] eq 'DIAXDI_ATS_INTERVENTIONS' ) {
            shift @array;
        }
        my %DIAXDI_ATS_INTERVENTIONS = ();
        my @DIAXDI_ATS_INTERVENTION;
        my %intervention;
        foreach my $elem (@array) {
            my @array = @$elem;
            my $head  = shift @array;
            if ( $head eq 'DIAXDI_ATS_INTERVENTION' ) {
                my $cond = shift @array if ( ref $array[0] eq 'HASH' );
                if ( exists $cond->{Cond} ) {
                    return "null" if ( &evalCond( $cond->{Cond} ) eq "false" );
                }
                foreach my $elem (@array) {
                    if ( ref $elem eq 'ARRAY' ) {
                        my @array = @$elem;
                        my $head  = shift @array;
                        if ( $head eq 'DIAXDI_ATS_ELEMENT_NAME' ) {
                            $intervention{$head} =
                              { content => resolveCont( $array[0] ) };
                        }
                        elsif ( $head eq 'DIAXDI_ATS_ABSTRACT_EN' ) {
                            $intervention{$head} =
                              { content => resolveCont( $array[0] ) };
                        }
                        elsif ( $head eq 'DIAXDI_ATS_INTERVENTION_TYPE' ) {
                            $intervention{$head} =
                              { content => resolveCont( $array[0] ) };
                        }
                        elsif ( $head eq 'DIAXDI_ATS_FEA_SETTING' ) {
                            my %DIAXDI_ATS_FEA_SETTING;
                            $DIAXDI_ATS_FEA_SETTING{'content'} = '   ';
                            foreach my $elem (@array) {
                                my @array = @$elem;
                                my $head  = shift @array;
                                if ( $head eq 'DIAXDI_ATS_CALIBRATION_LABELS' ) {
                                    $DIAXDI_ATS_FEA_SETTING{$head} =
                                      { content => resolveCont( $array[0] ) };
                                }
                                elsif ( $head eq 'DIAXDI_ATS_STANDBY_DEFAULT_VALUE' ) {
                                    $DIAXDI_ATS_FEA_SETTING{$head} =
                                      { content => resolveCont( $array[0] ) };
                                }
                                elsif ( $head eq 'DIAXDI_ATS_DATA_TYPE' ) {
                                    $DIAXDI_ATS_FEA_SETTING{$head} =
                                      { content => resolveCont( $array[0] ) };
                                }
                            }
                            $intervention{DIAXDI_ATS_FEA_SETTING} = \%DIAXDI_ATS_FEA_SETTING;
                        }
                        elsif ( $head eq 'DIAXDI_ATS_SPECIFICATION' ) {
                            my %DIAXDI_ATS_SPECIFICATION;
                            foreach my $elem (@array) {
                                my @array = @$elem;
                                my $head  = shift @array;
                                if ( $head eq 'DIAXDI_ATS_CLASS' ) {
                                    $DIAXDI_ATS_SPECIFICATION{$head} =
                                      { content => resolveCont( $array[0] ) };
                                }
                                elsif ( $head eq 'DIAXDI_ATS_PHYS_LOWER_LIMIT' ) {
                                    $DIAXDI_ATS_SPECIFICATION{$head} =
                                      { content => resolveCont( $array[0] ) };
                                }
                                elsif ( $head eq 'DIAXDI_ATS_PHYS_UPPER_LIMIT' ) {
                                    $DIAXDI_ATS_SPECIFICATION{$head} =
                                      { content => resolveCont( $array[0] ) };
                                }
                                elsif ( $head eq 'DIAXDI_ATS_CONVERSION' ) {
                                    my %DIAXDI_ATS_CONVERSION;
                                    foreach my $elem (@array) {
                                        my @array = @$elem;
                                        my $head  = shift @array;
                                        if ( $head eq 'DIAXDI_ATS_COMPU_METHOD' ) {
                                            $DIAXDI_ATS_CONVERSION{$head} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_ATS_CONV_FACTOR' ) {
                                            $DIAXDI_ATS_CONVERSION{$head} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_ATS_CONV_NORM' ) {
                                            $DIAXDI_ATS_CONVERSION{$head} = { content => resolveCont( $array[0] ) };
                                        }
                                        elsif ( $head eq 'DIAXDI_ATS_CONV_OFFSET' ) {
                                            $DIAXDI_ATS_CONVERSION{$head} = { content => resolveCont( $array[0] ) };
                                        }
                                    }
                                    $DIAXDI_ATS_SPECIFICATION{DIAXDI_ATS_CONVERSION} = \%DIAXDI_ATS_CONVERSION;
                                }
                                elsif ( $head eq 'DIAXDI_ATS_LIMIT_TYPE' ) {
                                    my %DIAXDI_ATS_LIMIT_TYPE;
                                    $DIAXDI_ATS_LIMIT_TYPE{'content'} = '    ';
                                    foreach my $elem (@array) {
                                        my @array    = @$elem;
                                        my $headdata = shift @array;
                                        if ( $headdata eq 'DIAXDI_ATS_STD_LIMIT_TYPE' ) {
                                            my %DIAXDI_ATS_STD_LIMIT_TYPE;
                                            foreach my $elem (@array) {
                                                my @array = @$elem;
                                                my $head  = shift @array;
                                                if ( $head eq 'DIAXDI_ATS_STD_LIMIT_ENGINESPEED' ) {
                                                    $DIAXDI_ATS_STD_LIMIT_TYPE{$head} = { content => resolveCont( $array[0] ) };
                                                }
                                                elsif ( $head eq 'DIAXDI_ATS_STD_LIMIT_VEHICLESPEED' ) {
                                                    $DIAXDI_ATS_STD_LIMIT_TYPE{$head} = { content => resolveCont( $array[0] ) };
                                                }
                                                elsif ( $head eq 'DIAXDI_ATS_STD_LIMIT_INTERVENTIONTIME' ) {
                                                    $DIAXDI_ATS_STD_LIMIT_TYPE{$head} = { content => resolveCont( $array[0] ) };
                                                }
                                                elsif ( $head eq 'DIAXDI_ATS_STD_LIMIT_BRK' ) {
                                                    $DIAXDI_ATS_STD_LIMIT_TYPE{$head} = { content => resolveCont( $array[0] ) };
                                                }
                                                elsif ( $head eq 'DIAXDI_ATS_STD_LIMIT_ACC' ) {
                                                    $DIAXDI_ATS_STD_LIMIT_TYPE{$head} = { content => resolveCont( $array[0] ) };
                                                }
                                                elsif ( $head eq 'DIAXDI_ATS_STD_LIMIT_ZEROSPEED' ) {
                                                    $DIAXDI_ATS_STD_LIMIT_TYPE{$head} = { content => resolveCont( $array[0] ) };
                                                }
                                                $DIAXDI_ATS_STD_LIMIT_TYPE{'content'} = '    ';
                                            }
                                            $DIAXDI_ATS_LIMIT_TYPE{$headdata} = \%DIAXDI_ATS_STD_LIMIT_TYPE;
                                        }
                                        $DIAXDI_ATS_SPECIFICATION{DIAXDI_ATS_LIMIT_TYPE} = \%DIAXDI_ATS_LIMIT_TYPE;
                                    }
                                }
                                else {

                                    conf_process::Exit("missing $head at DIAXDI_ATS_LIMIT\n");
                                }
                            }
                            $intervention{DIAXDI_ATS_SPECIFICATION} = \%DIAXDI_ATS_SPECIFICATION;
                            $intervention{'FileRef'}                = $fileRef;
                            $intervention{'Module'}                 = $whoami;
                        }
                        else {

                            conf_process::Log("missing $head at DIAXDI_ATS_SPECIFICATION\n");

                        }
                    }
                }
                my $atsinvelem = dclone( \%intervention );
                push @DIAXDI_ATS_INTERVENTION, $atsinvelem;
            }
        }
        my $return = \@DIAXDI_ATS_INTERVENTION;
        return $return;
    }

    sub getDSM_DFC {
        my $ref                = shift;
        my $fileRef            = shift;
        my $whoami             = shift;
        my $ELEMENT_NAME       = "";
        my $DESC               = "";
        my $DSM_DEB_METHOD     = "";
        my $DSM_CAL_PAR        = "";
        my $DSM_ELEMENT_COUNT  = "";
        my $DSM_LOCAL_INHIBIT  = "";
        my $DSM_SAME_TEST_COND = "";
        my $DSM_MIL            = "";
        my $DSM_ENG_SHUT_OFF   = "";
        my $DSM_RESET_AT_INIT  = "";
        my $DSM_DEB_MULCYCL    = "";
        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( ref($elem) eq 'HASH' ) {
                        if ( exists $$elem{Cond} ) {
                            my $condition = $$elem{Cond};
                            last if ( &evalCond($condition) eq "false" );
                        }
                    }
                    elsif ( $elem eq 'ELEMENT_NAME' ) {
                        $ELEMENT_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_DEB_METHOD' ) {
                        if ( exists( $array[1]->{Cond} ) ) {
                            my $condition = $array[1]->{Cond};
                            last if ( &evalCond($condition) eq "false" );
                            $DSM_DEB_METHOD = resolveCont( $array[2] );
                        }
                        else {
                            $DSM_DEB_METHOD = resolveCont( $array[1] );
                        }
                    }
                    elsif ( $elem eq 'DSM_CAL_PAR' ) {
                        $DSM_CAL_PAR = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_ELEMENT_COUNT' ) {
                        $DSM_ELEMENT_COUNT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_LOCAL_INHIBIT' ) {
                        $DSM_LOCAL_INHIBIT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_SAME_TEST_COND' ) {
                        $DSM_SAME_TEST_COND = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_MIL' ) {
                        $DSM_MIL = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_ENG_SHUT_OFF' ) {
                        $DSM_ENG_SHUT_OFF = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_RESET_AT_INIT' ) {
                        $DSM_RESET_AT_INIT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_DEB_MULCYCL' ) {
                        $DSM_DEB_MULCYCL = resolveCont( $array[1] );
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown dsm dfc element: $elem \n");

                        }
                    }
                }
            }
            elsif ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
        }
        if ( $ELEMENT_NAME eq "" ) {
            return "null";
        }
        return {
            ELEMENT_NAME       => { content => $ELEMENT_NAME },
            DESC               => { content => $DESC },
            DSM_DEB_METHOD     => { content => $DSM_DEB_METHOD },
            DSM_CAL_PAR        => { content => $DSM_CAL_PAR },
            DSM_ELEMENT_COUNT  => { content => $DSM_ELEMENT_COUNT },
            DSM_LOCAL_INHIBIT  => { content => $DSM_LOCAL_INHIBIT },
            DSM_SAME_TEST_COND => { content => $DSM_SAME_TEST_COND },
            DSM_MIL            => { content => $DSM_MIL },
            DSM_ENG_SHUT_OFF   => { content => $DSM_ENG_SHUT_OFF },
            DSM_RESET_AT_INIT  => { content => $DSM_RESET_AT_INIT },
            DSM_DEB_MULCYCL    => { content => $DSM_DEB_MULCYCL },
            'FileRef'          => $fileRef,
            'Module'           => $whoami,
        };
    }

    sub getDSM_XDI_DFC {
        my $ref     = shift;
        my $fileRef = shift;
        my $whoami  = shift;
        my $name    = shift;
        if ( defined $name ) {
            $whoami = $name . "_" . $whoami;
        }
        my $DSM_XDI_DFC_NAME                 = "";
        my $DSM_XDI_DFC_READY_GRP            = "";
        my $DSM_XDI_DFC_DEB_METHOD           = "";
        my $DSM_XDI_DFC_DEB_NAME             = "";
        my $DSM_XDI_DFC_COUNT                = "";
        my $DSM_XDI_DFC_DEB_DEF              = "";
        my $DSM_XDI_DFC_DEB_OK               = "";
        my $DSM_XDI_DFC_DEB_RATIO            = "";
        my $DSM_XDI_DFC_DEB_MUL_CYCL         = "";
        my $DSM_XDI_DFC_MIL                  = "";
        my $DSM_XDI_DFC_GRP_RPR              = "";
        my $DSM_XDI_DFC_RESET_AT_INI         = "";
        my $DSM_XDI_DFC_LOC_INHIBIT          = "";
        my @DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME = ();
        my @DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME = ();
        my @DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME = ();
        my @DSM_XDI_DFC_REPORTING            = ();

        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {

                    if ( ref($elem) eq 'HASH' ) {

                        last if ( &evalCond( $$elem{Cond} ) eq "false" );

                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_NAME' ) {
                        $DSM_XDI_DFC_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_READY_GRP' ) {
                        $DSM_XDI_DFC_READY_GRP = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_DEB_METHOD' ) {
                        if ( exists( $array[1]->{Cond} ) ) {
                            my $condition = $array[1]->{Cond};
                            last if ( &evalCond($condition) eq "false" );
                            $DSM_XDI_DFC_DEB_METHOD = resolveCont( $array[2] );
                        }
                        else {
                            $DSM_XDI_DFC_DEB_METHOD = resolveCont( $array[1] );
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_DEB_NAME' ) {
                        $DSM_XDI_DFC_DEB_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_COUNT' ) {
                        $DSM_XDI_DFC_COUNT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_DEB_DEF' ) {
                        $DSM_XDI_DFC_DEB_DEF = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_DEB_OK' ) {
                        $DSM_XDI_DFC_DEB_OK = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_DEB_RATIO' ) {
                        $DSM_XDI_DFC_DEB_RATIO = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_DEB_MUL_CYCL' ) {
                        $DSM_XDI_DFC_DEB_MUL_CYCL = resolveCont( $array[1] );
                        if ( $DSM_XDI_DFC_DEB_MUL_CYCL eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};
                                if ( evalCond($condition) eq "true" ) {
                                    $DSM_XDI_DFC_DEB_MUL_CYCL = resolveCont( $array[2] );
                                }
                                else {
                                    $DSM_XDI_DFC_DEB_MUL_CYCL = "no";
                                }
                            }
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_RESET_AT_INI' ) {
                        $DSM_XDI_DFC_RESET_AT_INI = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_MIL' ) {
                        $DSM_XDI_DFC_MIL = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_GRP_RPR' ) {
                        $DSM_XDI_DFC_GRP_RPR = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_LOC_INHIBIT' ) {
                        $DSM_XDI_DFC_LOC_INHIBIT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_REPORTING' ) {
                        my $conresult                  = "true";
                        my %reportHash                 = ();
                        my $DSM_XDI_DFC_REPORTING_PROC = "";
                        foreach my $testelem (@array) {
                            if ( ref $testelem eq 'HASH' ) {
                                if ( exists $testelem->{'Cond'} ) {
                                    my $condition = $testelem->{'Cond'};
                                    if ( &evalCond($condition) eq "false" ) {
                                        $conresult = "false";
                                    }
                                }
                            }
                            elsif ( ref $testelem eq 'ARRAY' ) {
                                my @temp = @{$testelem};
                                foreach my $subtestelem (@temp) {
                                    if ( $subtestelem eq 'DSM_XDI_DFC_REPORTING_PROC' ) {
                                        $reportHash{DSM_XDI_DFC_REPORTING_PROC} = { 'content' => resolveCont( $temp[1] ) };
                                    }
                                    elsif ( $subtestelem eq 'DSM_XDI_DFC_REPORTING_AR_RUN' ) {
                                        $reportHash{DSM_XDI_DFC_REPORTING_AR_RUN} = { 'content' => resolveCont( $temp[1] ) };
                                    }
                                    elsif ( ref $subtestelem eq 'HASH' ) {
                                        if ( ( $subtestelem->{'cont'} ) ne ( $reportHash{'DSM_XDI_DFC_REPORTING_PROC'} ) ) {
                                        }
                                    }
                                }
                            }
                            if ( $conresult eq "true" ) {
                                if (   exists $reportHash{DSM_XDI_DFC_REPORTING_PROC}
                                    && exists $reportHash{DSM_XDI_DFC_REPORTING_AR_RUN} )
                                {
                                    my $hash = dclone( \%reportHash );
                                    push @DSM_XDI_DFC_REPORTING, \%reportHash;
                                }
                            }
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp ne "" ) {
                            push @DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME, { 'content' => $temp };
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp ne "" ) {
                            push @DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME, { 'content' => $temp };
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp ne "" ) {
                            push @DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME, { 'content' => $temp };
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown DSM XDI DFC element $elem\n");

                        }
                    }
                }
            }
            elsif ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};

                return "null" if ( &evalCond($condition) eq "false" );
            }
        }
        if ( $DSM_XDI_DFC_NAME eq "" ) {
            return "null";
        }
        if (   ( uc($DSM_XDI_DFC_DEB_METHOD) eq "TIME_IN_ROW" )
            && ( ($DSM_XDI_DFC_LOC_INHIBIT) eq "no" ) )
        {
            return {
                'FileRef'              => $fileRef,
                'Module'               => $whoami,
                DSM_XDI_DFC_NAME       => { content => $DSM_XDI_DFC_NAME },
                DSM_XDI_DFC_READY_GRP  => { content => $DSM_XDI_DFC_READY_GRP },
                DSM_XDI_DFC_DEB_METHOD => { content => $DSM_XDI_DFC_DEB_METHOD },
                DSM_XDI_DFC_DEB_NAME   => { content => $DSM_XDI_DFC_DEB_NAME },
                DSM_XDI_DFC_COUNT      => { content => $DSM_XDI_DFC_COUNT },
                DSM_XDI_DFC_DEB_DEF    => { content => $DSM_XDI_DFC_DEB_DEF },
                DSM_XDI_DFC_DEB_OK     => { content => $DSM_XDI_DFC_DEB_OK },

                DSM_XDI_DFC_DEB_MUL_CYCL => { content => $DSM_XDI_DFC_DEB_MUL_CYCL },
                DSM_XDI_DFC_MIL          => { content => $DSM_XDI_DFC_MIL },
                DSM_XDI_DFC_GRP_RPR      => { content => $DSM_XDI_DFC_GRP_RPR },
                DSM_XDI_DFC_RESET_AT_INI => { content => $DSM_XDI_DFC_RESET_AT_INI },
                DSM_XDI_DFC_LOC_INHIBIT  => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                DSM_XDI_DFC_REPORTING    => \@DSM_XDI_DFC_REPORTING

            };
        }
        if (   ( uc($DSM_XDI_DFC_DEB_METHOD) eq "TIME_IN_ROW" )
            && ( ($DSM_XDI_DFC_LOC_INHIBIT) ne "no" ) )
        {
            return {
                'FileRef'                        => $fileRef,
                'Module'                         => $whoami,
                DSM_XDI_DFC_NAME                 => { content => $DSM_XDI_DFC_NAME },
                DSM_XDI_DFC_READY_GRP            => { content => $DSM_XDI_DFC_READY_GRP },
                DSM_XDI_DFC_DEB_METHOD           => { content => $DSM_XDI_DFC_DEB_METHOD },
                DSM_XDI_DFC_DEB_NAME             => { content => $DSM_XDI_DFC_DEB_NAME },
                DSM_XDI_DFC_COUNT                => { content => $DSM_XDI_DFC_COUNT },
                DSM_XDI_DFC_DEB_DEF              => { content => $DSM_XDI_DFC_DEB_DEF },
                DSM_XDI_DFC_DEB_OK               => { content => $DSM_XDI_DFC_DEB_OK },
                DSM_XDI_DFC_DEB_MUL_CYCL         => { content => $DSM_XDI_DFC_DEB_MUL_CYCL },
                DSM_XDI_DFC_MIL                  => { content => $DSM_XDI_DFC_MIL },
                DSM_XDI_DFC_GRP_RPR              => { content => $DSM_XDI_DFC_GRP_RPR },
                DSM_XDI_DFC_RESET_AT_INI         => { content => $DSM_XDI_DFC_RESET_AT_INI },
                DSM_XDI_DFC_LOC_INHIBIT          => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME,
                DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME,
                DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME,
                DSM_XDI_DFC_REPORTING            => \@DSM_XDI_DFC_REPORTING
            };
        }
        if (   ( uc($DSM_XDI_DFC_DEB_METHOD) eq "NATIVE" )
            || ( uc($DSM_XDI_DFC_DEB_METHOD) eq "NO_DEBOUNCE" ) )
        {
            if ( ($DSM_XDI_DFC_LOC_INHIBIT) eq "no" ) {
                return {
                    'FileRef'                => $fileRef,
                    'Module'                 => $whoami,
                    DSM_XDI_DFC_NAME         => { content => $DSM_XDI_DFC_NAME },
                    DSM_XDI_DFC_READY_GRP    => { content => $DSM_XDI_DFC_READY_GRP },
                    DSM_XDI_DFC_DEB_METHOD   => { content => $DSM_XDI_DFC_DEB_METHOD },
                    DSM_XDI_DFC_COUNT        => { content => $DSM_XDI_DFC_COUNT },
                    DSM_XDI_DFC_MIL          => { content => $DSM_XDI_DFC_MIL },
                    DSM_XDI_DFC_GRP_RPR      => { content => $DSM_XDI_DFC_GRP_RPR },
                    DSM_XDI_DFC_RESET_AT_INI => { content => $DSM_XDI_DFC_RESET_AT_INI },
                    DSM_XDI_DFC_LOC_INHIBIT  => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                    DSM_XDI_DFC_REPORTING    => \@DSM_XDI_DFC_REPORTING
                };
            }
            else {
                return {
                    'FileRef'                        => $fileRef,
                    'Module'                         => $whoami,
                    DSM_XDI_DFC_NAME                 => { content => $DSM_XDI_DFC_NAME },
                    DSM_XDI_DFC_READY_GRP            => { content => $DSM_XDI_DFC_READY_GRP },
                    DSM_XDI_DFC_DEB_METHOD           => { content => $DSM_XDI_DFC_DEB_METHOD },
                    DSM_XDI_DFC_COUNT                => { content => $DSM_XDI_DFC_COUNT },
                    DSM_XDI_DFC_MIL                  => { content => $DSM_XDI_DFC_MIL },
                    DSM_XDI_DFC_GRP_RPR              => { content => $DSM_XDI_DFC_GRP_RPR },
                    DSM_XDI_DFC_RESET_AT_INI         => { content => $DSM_XDI_DFC_RESET_AT_INI },
                    DSM_XDI_DFC_LOC_INHIBIT          => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                    DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME,
                    DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME,
                    DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME,
                    DSM_XDI_DFC_REPORTING            => \@DSM_XDI_DFC_REPORTING
                };
            }
        }
        if (   ( uc($DSM_XDI_DFC_DEB_METHOD) eq "EVENT_UP_DOWN_SMALL" )
            && ( ($DSM_XDI_DFC_LOC_INHIBIT) eq "no" ) )
        {
            return {
                'FileRef'                => $fileRef,
                'Module'                 => $whoami,
                DSM_XDI_DFC_NAME         => { content => $DSM_XDI_DFC_NAME },
                DSM_XDI_DFC_READY_GRP    => { content => $DSM_XDI_DFC_READY_GRP },
                DSM_XDI_DFC_DEB_METHOD   => { content => $DSM_XDI_DFC_DEB_METHOD },
                DSM_XDI_DFC_DEB_NAME     => { content => $DSM_XDI_DFC_DEB_NAME },
                DSM_XDI_DFC_COUNT        => { content => $DSM_XDI_DFC_COUNT },
                DSM_XDI_DFC_DEB_DEF      => { content => $DSM_XDI_DFC_DEB_DEF },
                DSM_XDI_DFC_DEB_OK       => { content => $DSM_XDI_DFC_DEB_OK },
                DSM_XDI_DFC_DEB_RATIO    => { content => $DSM_XDI_DFC_DEB_RATIO },
                DSM_XDI_DFC_DEB_MUL_CYCL => { content => $DSM_XDI_DFC_DEB_MUL_CYCL },
                DSM_XDI_DFC_MIL          => { content => $DSM_XDI_DFC_MIL },
                DSM_XDI_DFC_GRP_RPR      => { content => $DSM_XDI_DFC_GRP_RPR },
                DSM_XDI_DFC_RESET_AT_INI => { content => $DSM_XDI_DFC_RESET_AT_INI },
                DSM_XDI_DFC_LOC_INHIBIT  => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                DSM_XDI_DFC_REPORTING    => \@DSM_XDI_DFC_REPORTING
            };
        }
        if (   ( uc($DSM_XDI_DFC_DEB_METHOD) eq "EVENT_UP_DOWN_SMALL" )
            && ( ($DSM_XDI_DFC_LOC_INHIBIT) ne "no" ) )
        {
            return {
                'FileRef'                        => $fileRef,
                'Module'                         => $whoami,
                DSM_XDI_DFC_NAME                 => { content => $DSM_XDI_DFC_NAME },
                DSM_XDI_DFC_READY_GRP            => { content => $DSM_XDI_DFC_READY_GRP },
                DSM_XDI_DFC_DEB_METHOD           => { content => $DSM_XDI_DFC_DEB_METHOD },
                DSM_XDI_DFC_DEB_NAME             => { content => $DSM_XDI_DFC_DEB_NAME },
                DSM_XDI_DFC_COUNT                => { content => $DSM_XDI_DFC_COUNT },
                DSM_XDI_DFC_DEB_DEF              => { content => $DSM_XDI_DFC_DEB_DEF },
                DSM_XDI_DFC_DEB_OK               => { content => $DSM_XDI_DFC_DEB_OK },
                DSM_XDI_DFC_DEB_RATIO            => { content => $DSM_XDI_DFC_DEB_RATIO },
                DSM_XDI_DFC_DEB_MUL_CYCL         => { content => $DSM_XDI_DFC_DEB_MUL_CYCL },
                DSM_XDI_DFC_MIL                  => { content => $DSM_XDI_DFC_MIL },
                DSM_XDI_DFC_GRP_RPR              => { content => $DSM_XDI_DFC_GRP_RPR },
                DSM_XDI_DFC_RESET_AT_INI         => { content => $DSM_XDI_DFC_RESET_AT_INI },
                DSM_XDI_DFC_LOC_INHIBIT          => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME,
                DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME,
                DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME,
                DSM_XDI_DFC_REPORTING            => \@DSM_XDI_DFC_REPORTING
            };
        }
        if (   ( uc($DSM_XDI_DFC_DEB_METHOD) eq "TIME_UP_DOWN" )
            && ( ($DSM_XDI_DFC_LOC_INHIBIT) eq "no" ) )
        {
            return {
                'FileRef'                => $fileRef,
                'Module'                 => $whoami,
                DSM_XDI_DFC_NAME         => { content => $DSM_XDI_DFC_NAME },
                DSM_XDI_DFC_READY_GRP    => { content => $DSM_XDI_DFC_READY_GRP },
                DSM_XDI_DFC_DEB_METHOD   => { content => $DSM_XDI_DFC_DEB_METHOD },
                DSM_XDI_DFC_DEB_NAME     => { content => $DSM_XDI_DFC_DEB_NAME },
                DSM_XDI_DFC_COUNT        => { content => $DSM_XDI_DFC_COUNT },
                DSM_XDI_DFC_DEB_DEF      => { content => $DSM_XDI_DFC_DEB_DEF },
                DSM_XDI_DFC_DEB_OK       => { content => $DSM_XDI_DFC_DEB_OK },
                DSM_XDI_DFC_DEB_RATIO    => { content => $DSM_XDI_DFC_DEB_RATIO },
                DSM_XDI_DFC_DEB_MUL_CYCL => { content => $DSM_XDI_DFC_DEB_MUL_CYCL },
                DSM_XDI_DFC_MIL          => { content => $DSM_XDI_DFC_MIL },
                DSM_XDI_DFC_GRP_RPR      => { content => $DSM_XDI_DFC_GRP_RPR },
                DSM_XDI_DFC_RESET_AT_INI => { content => $DSM_XDI_DFC_RESET_AT_INI },
                DSM_XDI_DFC_LOC_INHIBIT  => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                DSM_XDI_DFC_REPORTING    => \@DSM_XDI_DFC_REPORTING
            };
        }
        if (   ( uc($DSM_XDI_DFC_DEB_METHOD) eq "TIME_UP_DOWN" )
            && ( ($DSM_XDI_DFC_LOC_INHIBIT) ne "no" ) )
        {
            return {
                'FileRef'                        => $fileRef,
                'Module'                         => $whoami,
                DSM_XDI_DFC_NAME                 => { content => $DSM_XDI_DFC_NAME },
                DSM_XDI_DFC_READY_GRP            => { content => $DSM_XDI_DFC_READY_GRP },
                DSM_XDI_DFC_DEB_METHOD           => { content => $DSM_XDI_DFC_DEB_METHOD },
                DSM_XDI_DFC_DEB_NAME             => { content => $DSM_XDI_DFC_DEB_NAME },
                DSM_XDI_DFC_COUNT                => { content => $DSM_XDI_DFC_COUNT },
                DSM_XDI_DFC_DEB_DEF              => { content => $DSM_XDI_DFC_DEB_DEF },
                DSM_XDI_DFC_DEB_OK               => { content => $DSM_XDI_DFC_DEB_OK },
                DSM_XDI_DFC_DEB_RATIO            => { content => $DSM_XDI_DFC_DEB_RATIO },
                DSM_XDI_DFC_DEB_MUL_CYCL         => { content => $DSM_XDI_DFC_DEB_MUL_CYCL },
                DSM_XDI_DFC_MIL                  => { content => $DSM_XDI_DFC_MIL },
                DSM_XDI_DFC_GRP_RPR              => { content => $DSM_XDI_DFC_GRP_RPR },
                DSM_XDI_DFC_RESET_AT_INI         => { content => $DSM_XDI_DFC_RESET_AT_INI },
                DSM_XDI_DFC_LOC_INHIBIT          => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME,
                DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME,
                DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME,
                DSM_XDI_DFC_REPORTING            => \@DSM_XDI_DFC_REPORTING
            };
        }
        if (   ( uc($DSM_XDI_DFC_DEB_METHOD) eq "TIME_UP_DOWN_SMALL" )
            && ( ($DSM_XDI_DFC_LOC_INHIBIT) eq "no" ) )
        {
            return {
                'FileRef'                => $fileRef,
                'Module'                 => $whoami,
                DSM_XDI_DFC_NAME         => { content => $DSM_XDI_DFC_NAME },
                DSM_XDI_DFC_READY_GRP    => { content => $DSM_XDI_DFC_READY_GRP },
                DSM_XDI_DFC_DEB_METHOD   => { content => $DSM_XDI_DFC_DEB_METHOD },
                DSM_XDI_DFC_DEB_NAME     => { content => $DSM_XDI_DFC_DEB_NAME },
                DSM_XDI_DFC_COUNT        => { content => $DSM_XDI_DFC_COUNT },
                DSM_XDI_DFC_DEB_DEF      => { content => $DSM_XDI_DFC_DEB_DEF },
                DSM_XDI_DFC_DEB_OK       => { content => $DSM_XDI_DFC_DEB_OK },
                DSM_XDI_DFC_DEB_RATIO    => { content => $DSM_XDI_DFC_DEB_RATIO },
                DSM_XDI_DFC_DEB_MUL_CYCL => { content => $DSM_XDI_DFC_DEB_MUL_CYCL },
                DSM_XDI_DFC_MIL          => { content => $DSM_XDI_DFC_MIL },
                DSM_XDI_DFC_GRP_RPR      => { content => $DSM_XDI_DFC_GRP_RPR },
                DSM_XDI_DFC_RESET_AT_INI => { content => $DSM_XDI_DFC_RESET_AT_INI },
                DSM_XDI_DFC_LOC_INHIBIT  => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                DSM_XDI_DFC_REPORTING    => \@DSM_XDI_DFC_REPORTING
            };
        }
        if (   ( uc($DSM_XDI_DFC_DEB_METHOD) eq "TIME_UP_DOWN_SMALL" )
            && ( ($DSM_XDI_DFC_LOC_INHIBIT) ne "no" ) )
        {
            return {
                'FileRef'                        => $fileRef,
                'Module'                         => $whoami,
                DSM_XDI_DFC_NAME                 => { content => $DSM_XDI_DFC_NAME },
                DSM_XDI_DFC_READY_GRP            => { content => $DSM_XDI_DFC_READY_GRP },
                DSM_XDI_DFC_DEB_METHOD           => { content => $DSM_XDI_DFC_DEB_METHOD },
                DSM_XDI_DFC_DEB_NAME             => { content => $DSM_XDI_DFC_DEB_NAME },
                DSM_XDI_DFC_COUNT                => { content => $DSM_XDI_DFC_COUNT },
                DSM_XDI_DFC_DEB_DEF              => { content => $DSM_XDI_DFC_DEB_DEF },
                DSM_XDI_DFC_DEB_OK               => { content => $DSM_XDI_DFC_DEB_OK },
                DSM_XDI_DFC_DEB_RATIO            => { content => $DSM_XDI_DFC_DEB_RATIO },
                DSM_XDI_DFC_DEB_MUL_CYCL         => { content => $DSM_XDI_DFC_DEB_MUL_CYCL },
                DSM_XDI_DFC_MIL                  => { content => $DSM_XDI_DFC_MIL },
                DSM_XDI_DFC_GRP_RPR              => { content => $DSM_XDI_DFC_GRP_RPR },
                DSM_XDI_DFC_RESET_AT_INI         => { content => $DSM_XDI_DFC_RESET_AT_INI },
                DSM_XDI_DFC_LOC_INHIBIT          => { content => $DSM_XDI_DFC_LOC_INHIBIT },
                DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME,
                DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME,
                DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME,
                DSM_XDI_DFC_REPORTING            => \@DSM_XDI_DFC_REPORTING
            };
        }
        return {
            'FileRef'                        => $fileRef,
            'Module'                         => $whoami,
            DSM_XDI_DFC_NAME                 => { content => $DSM_XDI_DFC_NAME },
            DSM_XDI_DFC_READY_GRP            => { content => $DSM_XDI_DFC_READY_GRP },
            DSM_XDI_DFC_DEB_METHOD           => { content => $DSM_XDI_DFC_DEB_METHOD },
            DSM_XDI_DFC_DEB_NAME             => { content => $DSM_XDI_DFC_DEB_NAME },
            DSM_XDI_DFC_COUNT                => { content => $DSM_XDI_DFC_COUNT },
            DSM_XDI_DFC_DEB_DEF              => { content => $DSM_XDI_DFC_DEB_DEF },
            DSM_XDI_DFC_DEB_OK               => { content => $DSM_XDI_DFC_DEB_OK },
            DSM_XDI_DFC_DEB_RATIO            => { content => $DSM_XDI_DFC_DEB_RATIO },
            DSM_XDI_DFC_DEB_MUL_CYCL         => { content => $DSM_XDI_DFC_DEB_MUL_CYCL },
            DSM_XDI_DFC_MIL                  => { content => $DSM_XDI_DFC_MIL },
            DSM_XDI_DFC_GRP_RPR              => { content => $DSM_XDI_DFC_GRP_RPR },
            DSM_XDI_DFC_RESET_AT_INI         => { content => $DSM_XDI_DFC_RESET_AT_INI },
            DSM_XDI_DFC_LOC_INHIBIT          => { content => $DSM_XDI_DFC_LOC_INHIBIT },
            DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFC_NAME,
            DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DFP_NAME,
            DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME => \@DSM_XDI_DFC_LOC_INHIBIT_DSQ_NAME,
            DSM_XDI_DFC_REPORTING            => \@DSM_XDI_DFC_REPORTING
        };
    }

    sub getDSM_FID {
        my $ref                  = shift;
        my $fileRef              = shift;
        my $whoami               = shift;
        my $ELEMENT_NAME         = "";
        my $DESC                 = "";
        my $DSM_IS_INHIBITED_BY  = "";
        my $DSM_INHIBITED_BY     = "";
        my $DSM_PROVIDING        = "none";
        my $DSM_SCHEDULING_MODE  = "";
        my $DSM_FID_LOCKED       = "";
        my $DSM_ON_TESTER_DEMAND = "";
        my @inhibits             = ();
        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'ELEMENT_NAME' ) {
                        $ELEMENT_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_IS_INHIBITED_BY' ) {
                        $DSM_IS_INHIBITED_BY = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_INHIBITED_BY' ) {
                        $DSM_INHIBITED_BY = resolveCont( $array[1] );
                        if ( $DSM_INHIBITED_BY eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};
                                if ( evalCond($condition) eq "true" ) {
                                    $DSM_INHIBITED_BY = resolveCont( $array[2] );
                                    push @inhibits, { 'content' => $DSM_INHIBITED_BY };
                                }
                            }
                        }
                        else {
                            if ( exists $array[1]->{'cont'} ) {
                                push @inhibits, { 'content' => $DSM_INHIBITED_BY };
                            }
                        }
                    }
                    elsif ( $elem eq 'DSM_PROVIDING' ) {
                        $DSM_PROVIDING = resolveCont( $array[1] );
                        if ( $DSM_PROVIDING eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};
                                if ( evalCond($condition) eq "true" ) {
                                    $DSM_PROVIDING = resolveCont( $array[2] );
                                }
                            }
                        }
                        else {
                            if ( exists $array[1]->{'cont'} ) {
                                $DSM_PROVIDING = resolveCont( $array[1] );
                            }
                        }
                    }
                    elsif ( $elem eq 'DSM_FID_SCHEDULING' ) {
                        my $arrref = \@array;
                        if ( ref $arrref eq "ARRAY" ) {
                            my @array = @$arrref;
                            foreach my $elem (@array) {
                                if ( $elem eq 'DSM_SCHEDULING_MODE' ) {
                                    $DSM_SCHEDULING_MODE = resolveCont( $array[1] );
                                }
                                elsif ( $elem eq 'DSM_FID_LOCKED' ) {
                                    $DSM_FID_LOCKED = resolveCont( $array[1] );
                                }
                                elsif ( $elem eq 'DSM_ON_TESTER_DEMAND' ) {
                                    $DSM_ON_TESTER_DEMAND = resolveCont( $array[1] );
                                }
                                else {
                                    if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                                        #ignore
                                    }
                                    else {

                                        conf_process::Log("unknown DSM FID SCHEDULING element $elem\n")
                                          if ( $elem ne 'DSM_FID_SCHEDULING' );
                                    }
                                }
                            }
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown DSM FID element $elem\n");

                        }
                    }
                }
            }
            elsif ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                last if ( &evalCond($condition) eq "false" );
            }
        }
        if ( $DSM_SCHEDULING_MODE ne "" ) {
            return {
                'FileRef'             => $fileRef,
                'Module'              => $whoami,
                'ELEMENT_NAME'        => { content => $ELEMENT_NAME },
                'DESC'                => { content => $DESC },
                'DSM_IS_INHIBITED_BY' => { content => $DSM_IS_INHIBITED_BY },
                'DSM_INHIBITED_BY'    => \@inhibits,
                'DSM_PROVIDING'       => { content => $DSM_PROVIDING },
                'DSM_FID_SCHEDULING'  => {
                    'DSM_SCHEDULING_MODE'  => { content => $DSM_SCHEDULING_MODE },
                    'DSM_FID_LOCKED'       => { content => $DSM_FID_LOCKED },
                    'DSM_ON_TESTER_DEMAND' => { content => $DSM_ON_TESTER_DEMAND },
                },
            };
        }
        if ( $ELEMENT_NAME eq "" ) {
            return "null";
        }
        return {
            'FileRef'             => $fileRef,
            'Module'              => $whoami,
            'ELEMENT_NAME'        => { content => $ELEMENT_NAME },
            'DESC'                => { content => $DESC },
            'DSM_IS_INHIBITED_BY' => { content => $DSM_IS_INHIBITED_BY },
            'DSM_INHIBITED_BY'    => \@inhibits,
            'DSM_PROVIDING'       => { content => $DSM_PROVIDING },
        };
    }

    sub getDSM_XDI_FID {
        my $ref     = shift;
        my $fileRef = shift;
        my $whoami  = shift;
        my $name    = shift;
        if ( defined $name ) {
            $whoami = $name . "_" . $whoami;
        }

        my $DSM_XDI_FID_NAME             = "";
        my $DESC                         = "";
        my $DSM_XDI_FID_PROVIDING_DFC    = "";
        my $DSM_XDI_FID_PROVIDING_DFP    = "";
        my $DSM_XDI_FID_PROVIDING_DSQ    = "none";
        my $DSM_XDI_FID_DECENTRAL_VAL    = "";
        my $DSM_XDI_FID_SCHED_MODE       = "";
        my $DSM_XDI_FID_IUMPR_VARIANT    = "";
        my $DSM_XDI_FID_ON_TESTER_DEMAND = "";
        my $DSM_XDI_FID_ENGINE_MODE      = "";
        my $DSM_XDI_FID_EXCL             = "";

        my @DSM_XDI_FID_PROVIDING_DFC_array = ();
        my @DSM_XDI_FID_PROVIDING_DFP_array = ();
        my @DSM_XDI_FID_PROVIDING_DSQ_array = ();
        my @DSM_XDI_FID_INHIBITED_BY_DFC    = ();
        my @DSM_XDI_FID_INHIBITED_BY_DSQ    = ();
        my @DSM_XDI_FID_EXCL                = ();
        my @DSM_XDI_FID_ENGINE_MODE         = ();

        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( ref($elem) eq 'HASH' ) {
                        if ( exists $$elem{Cond} ) {
                            last if ( &evalCond( $$elem{Cond} ) eq "false" );
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_NAME' ) {
                        $DSM_XDI_FID_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_PROVIDING_DFC' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};
                                if ( &evalCond($condition) eq "true" ) {
                                    $temp                      = resolveCont( $array[2] );
                                    $DSM_XDI_FID_PROVIDING_DFC = $temp;
                                }
                            }
                        }
                        if ( $temp ne "" ) {
                            $DSM_XDI_FID_PROVIDING_DFC = $temp;
                        }
                        if ( $DSM_XDI_FID_PROVIDING_DFC ne "" ) {
                            push @DSM_XDI_FID_PROVIDING_DFC_array, { 'content' => $temp };
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_PROVIDING_DFP' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};

                                if ( &evalCond($condition) eq "true" ) {
                                    $temp                      = resolveCont( $array[2] );
                                    $DSM_XDI_FID_PROVIDING_DFP = $temp;
                                }
                            }
                        }
                        if ( $temp ne "" ) {
                            $DSM_XDI_FID_PROVIDING_DFP = $temp;
                        }
                        if ( $DSM_XDI_FID_PROVIDING_DFP ne "" ) {
                            push @DSM_XDI_FID_PROVIDING_DFP_array, { 'content' => $temp };
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_PROVIDING_DSQ' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};

                                if ( &evalCond($condition) eq "true" ) {
                                    $temp                      = resolveCont( $array[2] );
                                    $DSM_XDI_FID_PROVIDING_DSQ = $temp;
                                }
                            }
                        }
                        if ( $temp ne "" ) {
                            $DSM_XDI_FID_PROVIDING_DSQ = $temp;
                        }
                        if ( $DSM_XDI_FID_PROVIDING_DSQ ne "" ) {
                            push @DSM_XDI_FID_PROVIDING_DSQ_array, { 'content' => $temp };
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_DECENTRAL_VAL' ) {
                        $DSM_XDI_FID_DECENTRAL_VAL = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_SCHED_MODE' ) {
                        $DSM_XDI_FID_SCHED_MODE = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_EXCL' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};
                                if ( &evalCond($condition) eq "true" ) {
                                    $temp             = resolveCont( $array[2] );
                                    $DSM_XDI_FID_EXCL = $temp;
                                }
                            }
                        }
                        if ( $temp ne "" ) {
                            $DSM_XDI_FID_EXCL = $temp;
                        }
                        if ( $DSM_XDI_FID_EXCL ne "" ) {
                            push @DSM_XDI_FID_EXCL, { 'content' => $temp };
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_ON_TESTER_DEMAND' ) {
                        $DSM_XDI_FID_ON_TESTER_DEMAND = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_ENGINE_MODE' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};

                                if ( &evalCond($condition) eq "true" ) {
                                    $temp                    = resolveCont( $array[2] );
                                    $DSM_XDI_FID_ENGINE_MODE = $temp;
                                }
                            }
                        }
                        if ( $temp ne "" ) {
                            $DSM_XDI_FID_ENGINE_MODE = $temp;
                        }
                        if ( $DSM_XDI_FID_ENGINE_MODE ne "" ) {
                            push @DSM_XDI_FID_ENGINE_MODE, { 'content' => $temp };
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_IUMPR' ) {
                        my $arrref = $array[1];
                        my @temp   = @$arrref;
                        foreach my $elem (@temp) {
                            if ( $elem eq 'DSM_XDI_FID_IUMPR_VARIANT' ) {
                                $DSM_XDI_FID_IUMPR_VARIANT = resolveCont( $temp[1] );
                            }
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_INHIBITED_BY_DFC' ) {
                        my $conresult                         = "true";
                        my %resHash                           = ();
                        my $DSM_XDI_FID_INHIBITED_BY_DFC_NAME = "";
                        foreach my $testelem (@array) {
                            if ( ref $testelem eq 'HASH' ) {
                                if ( exists $testelem->{'Cond'} ) {
                                    my $condition = $testelem->{'Cond'};
                                    if ( &evalCond($condition) eq "false" ) {
                                        $conresult = "false";
                                    }
                                }
                            }
                            elsif ( ref $testelem eq 'ARRAY' ) {
                                my @temp = @{$testelem};
                                foreach my $subtestelem (@temp) {
                                    if ( $subtestelem eq 'DSM_XDI_FID_INHIBITED_BY_DFC_NAME' ) {
                                        $resHash{DSM_XDI_FID_INHIBITED_BY_DFC_NAME} = { 'content' => resolveCont( $temp[1] ) };
                                    }
                                    elsif ( $subtestelem eq 'DSM_XDI_FID_INHIBITED_BY_DFC_LIMIT' ) {
                                        $resHash{DSM_XDI_FID_INHIBITED_BY_DFC_LIMIT} = { 'content' => resolveCont( $temp[1] ) };
                                    }
                                    elsif ( $subtestelem eq 'DSM_XDI_FID_INHIBITED_BY_DFC_CATEGORY' ) {
                                        $resHash{DSM_XDI_FID_INHIBITED_BY_DFC_CATEGORY} = { 'content' => resolveCont( $temp[1] ) };
                                    }
                                    elsif ( ref $subtestelem eq 'HASH' ) {
                                        if ( ( $subtestelem->{'cont'} ) ne ( $resHash{'DSM_XDI_FID_INHIBITED_BY_DFC_NAME'} ) ) {
                                        }
                                    }
                                }
                            }
                            if ( $conresult eq "true" ) {
                                if (   exists $resHash{DSM_XDI_FID_INHIBITED_BY_DFC_NAME}
                                    && exists $resHash{DSM_XDI_FID_INHIBITED_BY_DFC_LIMIT}
                                    && exists $resHash{DSM_XDI_FID_INHIBITED_BY_DFC_CATEGORY} )
                                {
                                    my $hash = dclone( \%resHash );
                                    push @DSM_XDI_FID_INHIBITED_BY_DFC, $hash;
                                }
                            }
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_FID_INHIBITED_BY_DSQ' ) {
                        my $conresult                         = "true";
                        my %resHash                           = ();
                        my $DSM_XDI_FID_INHIBITED_BY_DSQ_NAME = "";
                        foreach my $testelem (@array) {
                            if ( ref $testelem eq 'HASH' ) {
                                if ( exists $testelem->{'Cond'} ) {
                                    my $condition = $testelem->{'Cond'};
                                    if ( &evalCond($condition) eq "false" ) {
                                        $conresult = "false";
                                    }
                                }
                            }
                            elsif ( ref $testelem eq 'ARRAY' ) {
                                my @temp = @{$testelem};
                                foreach my $subtestelem (@temp) {
                                    if ( $subtestelem eq 'DSM_XDI_FID_INHIBITED_BY_DSQ_NAME' ) {
                                        $resHash{DSM_XDI_FID_INHIBITED_BY_DSQ_NAME} = { 'content' => resolveCont( $temp[1] ) };
                                    }
                                    elsif ( $subtestelem eq 'DSM_XDI_FID_INHIBITED_BY_DSQ_LIMIT' ) {
                                        $resHash{DSM_XDI_FID_INHIBITED_BY_DSQ_LIMIT} = { 'content' => resolveCont( $temp[1] ) };
                                    }
                                    elsif ( $subtestelem eq 'DSM_XDI_FID_INHIBITED_BY_DSQ_CATEGORY' ) {
                                        $resHash{DSM_XDI_FID_INHIBITED_BY_DSQ_CATEGORY} = { 'content' => resolveCont( $temp[1] ) };
                                    }
                                    elsif ( ref $subtestelem eq 'HASH' ) {
                                        if ( ( $subtestelem->{'cont'} ) ne ( $resHash{'DSM_XDI_FID_INHIBITED_BY_DSQ_NAME'} ) ) {
                                        }
                                    }
                                }
                            }
                            if ( $conresult eq "true" ) {
                                if (   exists $resHash{DSM_XDI_FID_INHIBITED_BY_DSQ_NAME}
                                    && exists $resHash{DSM_XDI_FID_INHIBITED_BY_DSQ_LIMIT}
                                    && exists $resHash{DSM_XDI_FID_INHIBITED_BY_DSQ_CATEGORY} )
                                {
                                    my $hash = dclone( \%resHash );
                                    push @DSM_XDI_FID_INHIBITED_BY_DSQ, \%resHash;
                                }
                            }
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown DSM XDI FID element: $elem\n");

                        }
                    }
                }
            }
        }
        if ( uc($DSM_XDI_FID_SCHED_MODE) eq "INHIBIT_ONLY" ) {
            my $return = {
                'FileRef'                   => $fileRef,
                'Module'                    => $whoami,
                'DSM_XDI_FID_NAME'          => { content => $DSM_XDI_FID_NAME },
                'DESC'                      => { content => $DESC },
                'DSM_XDI_FID_PROVIDING_DFC' => \@DSM_XDI_FID_PROVIDING_DFC_array,
                'DSM_XDI_FID_PROVIDING_DFP' => \@DSM_XDI_FID_PROVIDING_DFP_array,
                'DSM_XDI_FID_PROVIDING_DSQ' => \@DSM_XDI_FID_PROVIDING_DSQ_array,
                'DSM_XDI_FID_DECENTRAL_VAL' => { content => $DSM_XDI_FID_DECENTRAL_VAL },
                'DSM_XDI_FID_SCHED_MODE'    => { content => $DSM_XDI_FID_SCHED_MODE },
                'DSM_XDI_FID_IUMPR'         => {
                    'DSM_XDI_FID_IUMPR_VARIANT' => { content => $DSM_XDI_FID_IUMPR_VARIANT }
                },
                'DSM_XDI_FID_INHIBITED_BY_DFC' => \@DSM_XDI_FID_INHIBITED_BY_DFC,
                'DSM_XDI_FID_INHIBITED_BY_DSQ' => \@DSM_XDI_FID_INHIBITED_BY_DSQ,
            };
            return $return;
        }
        if ( uc($DSM_XDI_FID_SCHED_MODE) eq "SCHED_WO_ACK" ) {
            return {
                'FileRef'                   => $fileRef,
                'Module'                    => $whoami,
                'DSM_XDI_FID_NAME'          => { content => $DSM_XDI_FID_NAME },
                'DESC'                      => { content => $DESC },
                'DSM_XDI_FID_PROVIDING_DFC' => \@DSM_XDI_FID_PROVIDING_DFC_array,
                'DSM_XDI_FID_PROVIDING_DFP' => \@DSM_XDI_FID_PROVIDING_DFP_array,
                'DSM_XDI_FID_PROVIDING_DSQ' => \@DSM_XDI_FID_PROVIDING_DSQ_array,
                'DSM_XDI_FID_DECENTRAL_VAL' => { content => $DSM_XDI_FID_DECENTRAL_VAL },
                'DSM_XDI_FID_SCHED_MODE'    => { content => $DSM_XDI_FID_SCHED_MODE },
                'DSM_XDI_FID_EXCL'          => \@DSM_XDI_FID_EXCL,
                'DSM_XDI_FID_IUMPR'         => {
                    'DSM_XDI_FID_IUMPR_VARIANT' => { content => $DSM_XDI_FID_IUMPR_VARIANT }
                },
                'DSM_XDI_FID_INHIBITED_BY_DFC' => \@DSM_XDI_FID_INHIBITED_BY_DFC,
                'DSM_XDI_FID_INHIBITED_BY_DSQ' => \@DSM_XDI_FID_INHIBITED_BY_DSQ,
                'DSM_XDI_FID_ON_TESTER_DEMAND' => { content => $DSM_XDI_FID_ON_TESTER_DEMAND },
                'DSM_XDI_FID_ENGINE_MODE'      => \@DSM_XDI_FID_ENGINE_MODE,
            };
        }
        if ( $DSM_XDI_FID_NAME eq "" ) {
            return "null";
        }
        return {
            'FileRef'                   => $fileRef,
            'Module'                    => $whoami,
            'DSM_XDI_FID_NAME'          => { content => $DSM_XDI_FID_NAME },
            'DESC'                      => { content => $DESC },
            'DSM_XDI_FID_PROVIDING_DFC' => @DSM_XDI_FID_PROVIDING_DFC_array,
            'DSM_XDI_FID_PROVIDING_DFP' => @DSM_XDI_FID_PROVIDING_DFP_array,
            'DSM_XDI_FID_PROVIDING_DSQ' => @DSM_XDI_FID_PROVIDING_DSQ_array,
            'DSM_XDI_FID_IUMPR'         => {
                'DSM_XDI_FID_IUMPR_VARIANT' => { content => $DSM_XDI_FID_IUMPR_VARIANT }
            }
        };
    }

    sub getDSM_DSQ {
        my $ref               = shift;
        my $fileRef           = shift;
        my $whoami            = shift;
        my $ELEMENT_NAME      = "";
        my $DESC              = "";
        my $DSM_MESSAGE       = "";
        my $DSM_ELEMENT_COUNT = "";
        my $DSM_LOCAL_INHIBIT = "";
        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( ref($elem) eq 'HASH' ) {
                        if ( exists $$elem{Cond} ) {
                            my $condition = $$elem{Cond};

                            last if ( &evalCond($condition) eq "false" );
                        }
                    }
                    elsif ( $elem eq 'ELEMENT_NAME' ) {
                        $ELEMENT_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_MESSAGE' ) {
                        $DSM_MESSAGE = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_ELEMENT_COUNT' ) {
                        $DSM_ELEMENT_COUNT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_LOCAL_INHIBIT' ) {
                        $DSM_LOCAL_INHIBIT = resolveCont( $array[1] );
                        if ( $DSM_LOCAL_INHIBIT eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};
                                if ( evalCond($condition) eq "true" ) {
                                    $DSM_LOCAL_INHIBIT = resolveCont( $array[2] );
                                }
                            }
                        }
                        else {
                            if ( exists $array[1]->{'cont'} ) {
                                $DSM_LOCAL_INHIBIT = resolveCont( $array[1] );
                            }
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown DSM DSQ element $elem\n");

                        }
                    }
                }
            }
            elsif ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
        }
        if ( $ELEMENT_NAME eq "" ) {
            return "null";
        }
        return {
            'ELEMENT_NAME'      => { content => $ELEMENT_NAME },
            'DESC'              => { content => $DESC },
            'DSM_MESSAGE'       => { content => $DSM_MESSAGE },
            'DSM_ELEMENT_COUNT' => { content => $DSM_ELEMENT_COUNT },
            'DSM_LOCAL_INHIBIT' => { content => $DSM_LOCAL_INHIBIT },
            'FileRef'           => $fileRef,
            'Module'            => $whoami,
        };
    }

    sub getDSM_XDI_DSQ {
        my $ref     = shift;
        my $fileRef = shift;
        my $whoami  = shift;
        my $name    = shift;
        if ($name) {
            $whoami = $name . "_" . $whoami;
        }
        else {
            ###todo why no name ?
            $name = "";
        }
        my $DSM_XDI_DSQ_NAME                 = "";
        my $DESC                             = "";
        my $DSM_XDI_DSQ_COUNT                = "";
        my $DSM_XDI_DSQ_LOC_INHIBIT          = "";
        my @DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME = ();
        my @DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME = ();
        my @DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME = ();

        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( ref($elem) eq 'HASH' ) {
                        if ( exists $$elem{Cond} ) {
                            my $condition = $$elem{Cond};
                            last if ( &evalCond($condition) eq "false" );
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_DSQ_NAME' ) {
                        $DSM_XDI_DSQ_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DSQ_COUNT' ) {
                        $DSM_XDI_DSQ_COUNT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DSQ_LOC_INHIBIT' ) {
                        $DSM_XDI_DSQ_LOC_INHIBIT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME' ) {
                        my $DSM_XDI_DSQ_CONT = "";
                        my $temp             = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp eq "" ) {
                            if ( exists $array[1]->{'Cond'} ) {
                                my $condition = $array[1]->{'Cond'};
                                if ( &evalCond($condition) eq "true" ) {
                                    $temp             = resolveCont( $array[2] );
                                    $DSM_XDI_DSQ_CONT = $temp;
                                }
                            }
                        }
                        if ( $temp ne "" ) {
                            $DSM_XDI_DSQ_CONT = $temp;
                        }
                        if ( $DSM_XDI_DSQ_CONT ne "" ) {
                            push @DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME, { 'content' => $temp };
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp ne "" ) {
                            push @DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME, { 'content' => $temp };
                        }
                    }
                    elsif ( $elem eq 'DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME' ) {
                        my $temp = resolveCont( $array[1] );
                        $temp = clean($temp);
                        if ( $temp ne "" ) {
                            push @DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME, { 'content' => $temp };
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown DSM XDI DSQ element: $elem\n");
                        }
                    }
                }
            }
            elsif ( ref($elem) eq 'HASH' ) {
                if ( exists $$elem{Cond} ) {
                    my $condition = $$elem{Cond};
                    return "null"
                      if ( &evalCond($condition) eq "false" );
                }
            }
        }
        if ( $DSM_XDI_DSQ_NAME eq "null" || $DSM_XDI_DSQ_NAME eq "" ) {
            return "null";
        }
        if ( ($DSM_XDI_DSQ_LOC_INHIBIT) eq "no" ) {
            return {
                'DSM_XDI_DSQ_NAME' => { content => $DSM_XDI_DSQ_NAME },

                #'DESC'                             => { content => $DESC },
                'DSM_XDI_DSQ_COUNT'       => { content => $DSM_XDI_DSQ_COUNT },
                'DSM_XDI_DSQ_LOC_INHIBIT' => { content => $DSM_XDI_DSQ_LOC_INHIBIT },
                'FileRef'                 => $fileRef,
                'Module'                  => $whoami,
            };
        }
        if ( ($DSM_XDI_DSQ_LOC_INHIBIT) eq "yes" ) {
            return {
                'DSM_XDI_DSQ_NAME'                 => { content => $DSM_XDI_DSQ_NAME },
                'DESC'                             => { content => $DESC },
                'DSM_XDI_DSQ_COUNT'                => { content => $DSM_XDI_DSQ_COUNT },
                'DSM_XDI_DSQ_LOC_INHIBIT'          => { content => $DSM_XDI_DSQ_LOC_INHIBIT },
                'DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME' => \@DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME,
                'DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME' => \@DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME,
                'DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME' => \@DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME,
                'FileRef'                          => $fileRef,
                'Module'                           => $whoami,
            };
        }
        return {
            'DSM_XDI_DSQ_NAME'                 => { content => $DSM_XDI_DSQ_NAME },
            'DESC'                             => { content => $DESC },
            'DSM_XDI_DSQ_COUNT'                => { content => $DSM_XDI_DSQ_COUNT },
            'DSM_XDI_DSQ_LOC_INHIBIT'          => { content => $DSM_XDI_DSQ_LOC_INHIBIT },
            'DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME' => \@DSM_XDI_DSQ_LOC_INHIBIT_DFC_NAME,
            'DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME' => \@DSM_XDI_DSQ_LOC_INHIBIT_DFP_NAME,
            'DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME' => \@DSM_XDI_DSQ_LOC_INHIBIT_DSQ_NAME,
            'FileRef'                          => $fileRef,
            'Module'                           => $whoami,
        };
    }

    sub pushDIO {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        my $selfparam   = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        return "null" if ( &evalCond($condition) eq "false" );
                    }
                    if ( $subelem eq 'DIO_SIGNAL_REQUEST' ) {
                        my $DIO_ELEMENT = delib_glbscripts_support::getDIO_ELEMENT( $elem, $whoami, $confFileRef, $selfparam );
                        conf_process::Push( uc $whoami, [ "DIO", $subelem ], [$DIO_ELEMENT] )
                          if $DIO_ELEMENT ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {

                            conf_process::Log("subelement $subelem at DIO_signal\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub getDIO_ELEMENT {
        my $ref                  = shift;
        my $whoami               = shift;
        my $confFileRef          = shift;
        my $selfparam            = shift;
        my $DESC                 = "";
        my $DIO_SIGNAL_NAME      = "";
        my $DIO_DIR              = "";
        my $DIO_SIGNAL_LOCATION  = "ANY";
        my $DIO_ASIGNAL_NAME     = "";
        my $DIO_ASIGNAL_LOCATION = "";
        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'HASH' ) {
                if ( exists $$elem{Cond} ) {
                    my $condition = $$elem{Cond};
                    return "null" if ( &evalCond($condition) eq "false" );
                }
            }
            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'DIO_SIGNAL_NAME' ) {
                        $DIO_SIGNAL_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DIO_DIR' ) {
                        $DIO_DIR = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DIO_SIGNAL_LOCATION' ) {
                        $DIO_SIGNAL_LOCATION = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'DIO_ALIAS_SIGNAL' ) {
                        shift @array;
                        foreach my $elem (@array) {
                            my @array = @$elem;
                            my $head  = shift @array;
                            if ( $head eq 'DIO_SIGNAL_NAME' ) {
                                $DIO_ASIGNAL_NAME = resolveCont( $array[0] );
                            }
                            elsif ( $head eq 'DIO_SIGNAL_LOCATION' ) {
                                $DIO_ASIGNAL_LOCATION = resolveCont( $array[0] );
                            }
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown DIO element: $elem\n");
                            conf_process::Log( "with value: " . resolveCont( $array[1] ) . "\n" );
                        }
                    }
                }
            }
        }
        $DESC .= $whoami;
        my $FileRef = $confFileRef;
        my $return  = "";
        if ( $selfparam->{element}->{'ECU_GENR_SY'} > 5 ) {
            $return = {
                'FileRef'         => $FileRef,
                'DESC'            => { content => $DESC },
                'DIO_SIGNAL_NAME' => { content => $DIO_SIGNAL_NAME },
                'DIO_DIR'         => { content => $DIO_DIR }
            };
            if ( $DIO_ASIGNAL_NAME ne '' ) {
                $return = {
                    'FileRef'          => $FileRef,
                    'DESC'             => { content => $DESC },
                    'DIO_SIGNAL_NAME'  => { content => $DIO_SIGNAL_NAME },
                    'DIO_DIR'          => { content => $DIO_DIR },
                    'DIO_ALIAS_SIGNAL' => [
                        {
                            'DIO_SIGNAL_NAME' => { content => $DIO_ASIGNAL_NAME }
                        }
                    ]
                };
            }
        }
        else {
            $return = {
                'FileRef'             => $FileRef,
                'DESC'                => { content => $DESC },
                'DIO_SIGNAL_NAME'     => { content => $DIO_SIGNAL_NAME },
                'DIO_DIR'             => { content => $DIO_DIR },
                'DIO_SIGNAL_LOCATION' => { content => $DIO_SIGNAL_LOCATION },
            };
            if ( $DIO_ASIGNAL_NAME ne '' ) {
                $return = {
                    'FileRef'             => $FileRef,
                    'DESC'                => { content => $DESC },
                    'DIO_SIGNAL_NAME'     => { content => $DIO_SIGNAL_NAME },
                    'DIO_DIR'             => { content => $DIO_DIR },
                    'DIO_SIGNAL_LOCATION' => { content => $DIO_SIGNAL_LOCATION },
                    'DIO_ALIAS_SIGNAL'    => [
                        {
                            'DIO_SIGNAL_NAME'     => { content => $DIO_ASIGNAL_NAME },
                            'DIO_SIGNAL_LOCATION' => { content => $DIO_ASIGNAL_LOCATION },
                        }
                    ]
                };
            }
        }
        return $return;
    }

    sub pushPWMOUT {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        my $selfparam   = shift;
        my $subelem;
        my $PWMOUT_ELEMENT;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if &evalCond($condition) eq "false";
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        return "null" if ( &evalCond($condition) eq "false" );
                    }
                    elsif ( $subelem eq 'PWMOUTREQUEST' ) {
                        $PWMOUT_ELEMENT = delib_glbscripts_support::getPWMOUT( $elem, $selfparam );
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {

                            conf_process::Log("Subelem: $subelem at pwmoutrequest\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
                if ( $PWMOUT_ELEMENT ne "null" ) {
                    conf_process::Push( uc $whoami, [ "PWMOUT", "PWMOUTREQUEST" ], $PWMOUT_ELEMENT );
                }
            }
        }
    }

    sub getPWMOUT {
        my $ref                     = shift;
        my $selfparam               = shift;
        my $DESC                    = "";
        my $PWMOUTSIGNALNAME        = "";
        my $PWMOUT_SIGNAL_LOCATION  = "";
        my $PWMOUT_ALIAS_SIGNAL     = "";
        my $PWMOUT_SIGNALNAME       = "";
        my $PWMOUT_ASIGNAL_LOCATION = "";
        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( ref($elem) eq 'HASH' ) {
                        if ( exists $$elem{Cond} ) {
                            my $condition = $$elem{Cond};
                            if ( &evalCond($condition) eq "false" ) {
                                return "null";
                            }
                        }
                    }
                    if ( $elem eq 'PWMOUTSIGNALNAME' ) {
                        $PWMOUTSIGNALNAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'PWMOUT_SIGNAL_LOCATION' ) {
                        $PWMOUT_SIGNAL_LOCATION = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'PWMOUT_ALIAS_SIGNAL' ) {
                        shift @array;
                        foreach my $elem (@array) {
                            if ( ref $elem eq 'ARRAY' ) {
                                my @array = @$elem;
                                my $head  = shift @array;
                                if ( $head eq 'PWMOUT_SIGNALNAME' ) {
                                    $PWMOUT_SIGNALNAME = $array[0]->{cont};
                                }
                                elsif ( $head eq 'PWMOUT_SIGNAL_LOCATION' ) {
                                    $PWMOUT_ASIGNAL_LOCATION = $array[0]->{cont};
                                }
                            }
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown PWMOUT element: $elem\n");
                            conf_process::Log( "with value: " . resolveCont( $array[1] ) . "\n" );
                        }
                    }
                }
            }
        }
        my $return = "";
        if ( $selfparam->{element}->{'ECU_GENR_SY'} > 5 ) {
            $return = [
                {
                    (
                        'Module'           => 'DELib',
                        'FileRef'          => 'delib_glbscripts_support.pm',
                        'PWMOUTSIGNALNAME' => { content => $PWMOUTSIGNALNAME }
                    )
                }
            ];
            if ( $PWMOUT_SIGNALNAME ne '' ) {
                $return = [
                    {
                        (
                            'Module'              => 'DELib',
                            'FileRef'             => 'delib_glbscripts_support.pm',
                            'PWMOUTSIGNALNAME'    => { content => $PWMOUTSIGNALNAME },
                            'PWMOUT_ALIAS_SIGNAL' => [
                                {
                                    'PWMOUT_SIGNALNAME'      => { content => $PWMOUT_SIGNALNAME },
                                    'PWMOUT_SIGNAL_LOCATION' => { content => $PWMOUT_ASIGNAL_LOCATION }
                                }
                            ]
                        )
                    }
                ];
            }
        }
        else {
            $return = [
                {
                    (
                        'Module'                 => 'DELib',
                        'FileRef'                => 'delib_glbscripts_support.pm',
                        'PWMOUTSIGNALNAME'       => { content => $PWMOUTSIGNALNAME },
                        'PWMOUT_SIGNAL_LOCATION' => { content => $PWMOUT_SIGNAL_LOCATION }
                    )
                }
            ];
            if ( $PWMOUT_SIGNALNAME ne '' ) {
                $return = [
                    {
                        (
                            'Module'                 => 'DELib',
                            'FileRef'                => 'delib_glbscripts_support.pm',
                            'PWMOUTSIGNALNAME'       => { content => $PWMOUTSIGNALNAME },
                            'PWMOUT_SIGNAL_LOCATION' => { content => $PWMOUT_SIGNAL_LOCATION },
                            'PWMOUT_ALIAS_SIGNAL'    => [
                                {
                                    'PWMOUT_SIGNALNAME'      => { content => $PWMOUT_SIGNALNAME },
                                    'PWMOUT_SIGNAL_LOCATION' => { content => $PWMOUT_ASIGNAL_LOCATION }
                                }
                            ]
                        )
                    }
                ];
            }
        }
        return $return;
    }

    sub pushPWMIN {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        return "null" if ( &evalCond($condition) eq "false" );
                    }
                    if ( $subelem eq 'PWMIN_SIGNAL_REQUEST' ) {
                        my $PWMIN_ELEMENT = delib_glbscripts_support::getPWMIN( $elem, $whoami, $confFileRef );
                        conf_process::Push( uc $whoami, [ "PWMIN", $subelem ], [$PWMIN_ELEMENT] )
                          if $PWMIN_ELEMENT ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {
                            conf_process::Log("Subelem: $subelem at PWMIN\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub getPWMIN {
        my $ref              = shift;
        my $whoami           = shift;
        my $confFileRef      = shift;
        my $DESC             = "";
        my $PWMIN_SIGNALNAME = "";
        my $PWMIN_USED       = "";
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                if ( &evalCond($condition) eq "false" ) {
                    return "null";
                }
            }
            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'PWMIN_SIGNALNAME' ) {
                        $PWMIN_SIGNALNAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'PWMIN_USED' ) {
                        $PWMIN_USED = resolveCont( $array[1] );
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown PWMIN element: $elem\n");
                            conf_process::Log( "with value: " . resolveCont( $array[1] ) . "\n" );
                        }
                    }
                }
            }
        }
        $DESC .= $whoami;
        my $FileRef = $confFileRef;
        my $return  = {
            'FileRef'          => $FileRef,
            'DESC'             => { content => $DESC },
            'PWMIN_SIGNALNAME' => { content => $PWMIN_SIGNALNAME },
            'PWMIN_USED'       => { content => $PWMIN_USED },
        };
        return $return;
    }

    sub pushBYP {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    if ( $subelem eq 'BYP_INTERVENTIONPOINT' ) {
                        my $BYP_ELEMENT = delib_glbscripts_support::getBYP( $elem, $whoami, $confFileRef );
                        conf_process::Push( uc $whoami, [ "BYP", $subelem ], [$BYP_ELEMENT] )
                          if $BYP_ELEMENT ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {

                            conf_process::Log("Subelem: $subelem at BYP\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub getBYP {
        my $ref                        = shift;
        my $whoami                     = shift;
        my $confFileRef                = shift;
        my $DESC                       = "";
        my $BYP_INTERVENTIONPOINT_NAME = "";
        my $BYP_HOOK_NAME              = "";
        my $BYP_HOOK_VARIABLE          = "";
        my $BYP_HOOK_DATATYPE          = "";
        my $BYP_HOOK_TYPE              = "";
        my @hooks;

        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            if ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'BYP_INTERVENTIONPOINT_NAME' ) {
                        $BYP_INTERVENTIONPOINT_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'BYP_HOOK' ) {
                        foreach my $elem (@array) {
                            if ( ref($elem) eq 'ARRAY' ) {
                                my @array = @$elem;
                                foreach my $elem (@array) {
                                    if ( $elem eq 'BYP_HOOK_NAME' ) {
                                        $BYP_HOOK_NAME = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'BYP_HOOK_VARIABLE' ) {
                                        $BYP_HOOK_VARIABLE = resolveCont( $array[1] );
                                        my $BYP_HOOK_DATATYPE = "";
                                        my $BYP_HOOK_TYPE     = "";
                                    }
                                    elsif ( $elem eq 'BYP_HOOK_DATATYPE' ) {
                                        $BYP_HOOK_DATATYPE = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'BYP_HOOK_TYPE' ) {
                                        $BYP_HOOK_TYPE = resolveCont( $array[1] );
                                    }
                                    else {
                                        if (   $elem =~ /HASH/
                                            || $elem =~ /ARRAY/ )
                                        {

                                            #ignore
                                        }
                                        else {

                                            conf_process::Log("unknown BYP_HOOK element: $elem \n");
                                        }
                                    }
                                }
                            }
                            if (   $BYP_HOOK_NAME ne ""
                                && $BYP_HOOK_VARIABLE ne ""
                                && $BYP_HOOK_DATATYPE ne ""
                                && $BYP_HOOK_TYPE ne "" )
                            {
                                push @hooks,
                                  {
                                    'BYP_HOOK_NAME'     => { content => $BYP_HOOK_NAME },
                                    'BYP_HOOK_VARIABLE' => { content => $BYP_HOOK_VARIABLE },
                                    'BYP_HOOK_DATATYPE' => { content => $BYP_HOOK_DATATYPE },
                                    'BYP_HOOK_TYPE'     => { content => $BYP_HOOK_TYPE }
                                  };
                                $BYP_HOOK_NAME     = "";
                                $BYP_HOOK_VARIABLE = "";
                                $BYP_HOOK_DATATYPE = "";
                                $BYP_HOOK_TYPE     = "";
                            }
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown BYP element: $elem\n");
                            conf_process::Log( "with value: " . resolveCont( $array[1] ) . "\n" );
                        }
                    }
                }
            }
        }
        return {
            'Module'                     => $whoami,
            'FileRef'                    => $confFileRef,
            'BYP_INTERVENTIONPOINT_NAME' => { content => $BYP_INTERVENTIONPOINT_NAME },
            'BYP_HOOK'                   => \@hooks
        };
    }

    sub pushETC {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    if ( $subelem eq 'ETC_TEST' ) {
                        my $ETC_ELEMENT = delib_glbscripts_support::getETC($elem);
                        conf_process::Push( uc $whoami, [ "ETC", $subelem ], [$ETC_ELEMENT] )
                          if $ETC_ELEMENT ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {
                            my %hash = %$subelem;

                            conf_process::Log("Subelem: $subelem at ETC TEST\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub getETC {
        my $ref                           = shift;
        my $DESC                          = "";
        my $ETC_NAME                      = "";
        my $ETC_DESC                      = "";
        my $ETC_TEST_LOCK                 = "";
        my $ETC_RETVAL_NUM                = "";
        my $ETC_RETURNVALUES              = "";
        my $ETC_FUNCTIONS                 = "";
        my $ETC_TEST_LOCKING_LIST         = "";
        my $ETC_STANDARD_TEST_ABORTREASON = "";
        my $ETC_ARG_NUM                   = "";
        my $ETC_RETURNVALUE_DESC;
        my $ETC_RETURNVALUE_ID;
        my $ETC_RETURNVALUE_MESSAGENAME;
        my $ETC_LIMIT_LOW;
        my $ETC_LIMIT_HIGH;
        my $ETC_START_FCT;
        my $ETC_STOP_FCT;
        my $ETC_GETSTATUS_FCT;
        my $ETC_GETABORTREASON_FCT;
        my $ETC_STANDARD_TEST_ABORTREASONS = {};
        my @estararray                     = ();

        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'ETC_NAME' ) {
                        $ETC_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ETC_DESC' ) {
                        $ETC_DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ETC_STANDARD_TEST' ) {
                        foreach my $elem (@array) {
                            if ( ref($elem) eq 'ARRAY' ) {
                                my @array = @$elem;
                                foreach my $elem (@array) {
                                    if ( $elem eq 'ETC_RETVAL_NUM' ) {
                                        $ETC_RETVAL_NUM = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'ETC_RETURNVALUES' ) {
                                        my @retvalarray = @{ $array[1] };
                                        foreach my $elem (@retvalarray) {
                                            if ( $elem eq 'ETC_RETURNVALUE' ) {

                                                #alles gut
                                            }
                                            elsif ( ref($elem) eq 'ARRAY' ) {
                                                if ( $$elem[0] eq 'ETC_RETURNVALUE_DESC' ) {
                                                    $ETC_RETURNVALUE_DESC = resolveCont( $$elem[1] );
                                                }
                                                elsif ( $$elem[0] eq 'ETC_RETURNVALUE_ID' ) {
                                                    $ETC_RETURNVALUE_ID = resolveCont( $$elem[1] );
                                                }
                                                elsif ( $$elem[0] eq 'ETC_RETURNVALUE_MESSAGENAME' ) {
                                                    $ETC_RETURNVALUE_MESSAGENAME = resolveCont( $$elem[1] );
                                                }
                                                elsif ( $$elem[0] eq 'ETC_RETURNVALUE_LIMITS' ) {
                                                    my @retvallimits = @{ $$elem[1] };
                                                    foreach my $elem (@retvallimits) {
                                                        if ( $elem eq 'ETC_LIMIT_LOW' ) {
                                                            $ETC_LIMIT_LOW = resolveCont( $retvallimits[1] );
                                                        }
                                                        elsif ( $elem eq 'ETC_LIMIT_HIGH' ) {
                                                            $ETC_LIMIT_HIGH = resolveCont( $retvallimits[1] );
                                                        }
                                                        else {
                                                            if ( ref($elem) ne 'HASH' ) {
                                                                conf_process::Log("ERROR: $elem not known at ETC_RETURNVALUE_LIMITS\n");
                                                            }
                                                        }
                                                    }
                                                }
                                                else {
                                                    if ( ref($elem) ne 'HASH' ) {
                                                        conf_process::Log("ERROR: $elem not known at ETC_RETURNVALUE\n");
                                                    }
                                                }
                                            }
                                            else {
                                                if ( ref($elem) ne 'HASH' ) {
                                                    conf_process::Log("ERROR: $elem not known at ETC_RETURNVALUE\n");
                                                }
                                            }
                                        }
                                    }
                                    elsif ( $elem eq 'ETC_FUNCTIONS' ) {
                                        my @etcfunctions = @array;
                                        foreach my $elem (@etcfunctions) {
                                            if ( ref($elem) eq 'ARRAY' ) {
                                                my @array = @$elem;
                                                foreach my $selem (@array) {
                                                    if ( $selem eq 'ETC_START_FCT' ) {
                                                        $ETC_START_FCT = resolveCont( $array[1] );
                                                    }
                                                    elsif ( $selem eq 'ETC_STOP_FCT' ) {
                                                        $ETC_STOP_FCT = resolveCont( $array[1] );
                                                    }
                                                    elsif ( $selem eq 'ETC_GETSTATUS_FCT' ) {
                                                        $ETC_GETSTATUS_FCT = resolveCont( $array[1] );
                                                    }
                                                    elsif ( $selem eq 'ETC_GETABORTREASON_FCT' ) {
                                                        $ETC_GETABORTREASON_FCT = resolveCont( $array[1] );
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    elsif ( $elem eq 'ETC_ARG_NUM' ) {
                                        $ETC_ARG_NUM = resolveCont( $array[1] );
                                    }
                                    elsif ( $elem eq 'ETC_TEST_LOCKING_LIST' ) {
                                        my @etl = @{ $array[1] };
                                        foreach my $elem (@etl) {
                                            if ( $elem eq 'ETC_TEST_LOCK' ) {
                                                $ETC_TEST_LOCK = resolveCont( $etl[1] );
                                            }
                                            else {
                                                if ( ref($elem) ne 'HASH' ) {
                                                    conf_process::Log("ERROR: $elem not known at ETC_TEST_LOCKING_LIST\n");
                                                }
                                            }
                                        }
                                    }
                                    elsif ( $elem eq 'ETC_STANDARD_TEST_ABORTREASONS' ) {
                                        foreach my $elem (@array) {
                                            my $ETC_STANDARD_TEST_ABORTREASON_VALUE_NAME;
                                            my $ETC_STANDARD_TEST_ABORTREASON_VALUE_DESC;
                                            if ( ref($elem) eq 'ARRAY' ) {
                                                $ETC_STANDARD_TEST_ABORTREASON_VALUE_NAME = $elem->[1]->[1]->[1]->{'cont'};
                                                $ETC_STANDARD_TEST_ABORTREASON_VALUE_DESC = $elem->[1]->[2]->[1]->{'cont'};
                                            }
                                            if ( defined($ETC_STANDARD_TEST_ABORTREASON_VALUE_DESC) ) {
                                                my $estarv = {
                                                    'ETC_STANDARD_TEST_ABORTREASON_VALUE_NAME' => {
                                                        'content' => $ETC_STANDARD_TEST_ABORTREASON_VALUE_NAME
                                                    },
                                                    'ETC_STANDARD_TEST_ABORTREASON_VALUE_DESC' => {
                                                        'content' => $ETC_STANDARD_TEST_ABORTREASON_VALUE_DESC
                                                    }
                                                };
                                                push @estararray, $estarv;
                                            }
                                        }
                                    }
                                    else {
                                        if (   $elem =~ /HASH/
                                            || $elem =~ /ARRAY/ )
                                        {

                                            #ignore
                                        }
                                        else {
                                            conf_process::Log("unknown ETC_STANDARD_TEST element: $elem \n");
                                        }
                                    }
                                }
                            }
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("unknown ETC element: $elem\n");
                            conf_process::Log( "with value: " . resolveCont( $array[1] ) . "\n" );
                        }
                    }
                }
            }
        }
        my $return = {
            'ETC_NAME'          => { 'content' => $ETC_NAME },
            'ETC_DESC'          => { 'content' => $ETC_DESC },
            'ETC_STANDARD_TEST' => {
                'ETC_RETVAL_NUM'        => { 'content'       => $ETC_RETVAL_NUM },
                'ETC_TEST_LOCKING_LIST' => { 'ETC_TEST_LOCK' => [ { 'content' => $ETC_TEST_LOCK } ], },
                'ETC_STANDARD_TEST_ABORTREASONS' => {
                    'ETC_STANDARD_TEST_ABORTREASONS_VALUE_CODED' => {
                        'ETC_STANDARD_TEST_ABORTREASON_VALUE' => \@estararray,
                    }
                },
                'ETC_RETURNVALUES' => {
                    'ETC_RETURNVALUE' => [
                        {
                            'ETC_RETURNVALUE_MESSAGENAME' => { 'content' => $ETC_RETURNVALUE_MESSAGENAME },
                            'ETC_RETURNVALUE_ID'          => { 'content' => $ETC_RETURNVALUE_ID },
                            'ETC_RETURNVALUE_LIMITS'      => {
                                'ETC_LIMIT_LOW'  => { 'content' => $ETC_LIMIT_LOW },
                                'ETC_LIMIT_HIGH' => { 'content' => $ETC_LIMIT_HIGH },
                            },
                            'ETC_RETURNVALUE_DESC' => { 'content' => $ETC_RETURNVALUE_DESC }
                        }
                    ]
                },
                'ETC_ARG_NUM'   => { 'content' => '0' },
                'ETC_FUNCTIONS' => {
                    'ETC_GETABORTREASON_FCT' => { 'content' => $ETC_GETABORTREASON_FCT },
                    'ETC_START_FCT'          => { 'content' => $ETC_START_FCT },
                    'ETC_GETSTATUS_FCT'      => { 'content' => $ETC_GETSTATUS_FCT },
                    'ETC_STOP_FCT'           => { 'content' => $ETC_STOP_FCT }
                }
            }
        };
        return $return;
    }

    sub pushATS {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    if ( $subelem eq 'ATS_ELEMENT' ) {
                        my $ATS_ELEMENT = delib_glbscripts_support::getATS_ELEMENT($elem);
                        conf_process::Push( uc $whoami, [ "ATS", $subelem ], [$ATS_ELEMENT] )
                          if $ATS_ELEMENT ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {

                            conf_process::Log("Subelem: $subelem at ATS ELEMENT\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub getATS_ELEMENT {
        my $ref                       = shift;
        my $ATS_ELEMENT_NAME          = "";
        my $DESC                      = "";
        my $ATS_CLASS                 = "";
        my $ATS_TEST_DEACTIVATED      = "";
        my $ATS_LIMIT_TYPE_MASK       = "";
        my $ATS_LOWER_LIMIT           = "";
        my $ATS_UPPER_LIMIT           = "";
        my $ATS_CONV_FACTOR           = "";
        my $ATS_CONV_OFFEST           = "";
        my $ATS_CONV_NORM             = "";
        my $ATS_CONV_LIMIT            = "";
        my $ATS_STANDBY_DEFAULT_VALUE = "";
        my $ATS_COMPU_METHOD          = "";
        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'ATS_ELEMENT_NAME' ) {
                        $ATS_ELEMENT_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_CLASS' ) {
                        $ATS_CLASS = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_TEST_DEACTIVATED' ) {
                        $ATS_TEST_DEACTIVATED = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_LIMIT_TYPE_MASK' ) {
                        $ATS_LIMIT_TYPE_MASK = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_LOWER_LIMIT' ) {
                        $ATS_LOWER_LIMIT = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_UPPER_LIMIT' ) {
                        $ATS_UPPER_LIMIT = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_CONV_FACTOR' ) {
                        $ATS_CONV_FACTOR = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_CONV_LIMIT' ) {
                        $ATS_CONV_LIMIT = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_CONV_NORM' ) {
                        $ATS_CONV_NORM = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_CONV_OFFSET' ) {
                        $ATS_CONV_OFFEST = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_STANDBY_DEFAULT_VALUE' ) {
                        $ATS_STANDBY_DEFAULT_VALUE = resolveATSCont( $array[1] );
                    }
                    elsif ( $elem eq 'ATS_COMPU_METHOD' ) {
                        $ATS_COMPU_METHOD = resolveATSCont( $array[1] );
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("\n\nunknown ATS element: $elem\n");
                            conf_process::Log( "with value: " . resolveCont( $array[1] ) . "\n" );
                        }
                    }
                }
            }
        }
        my $return = {
            'ATS_ELEMENT_NAME'          => { 'content' => $ATS_ELEMENT_NAME },
            'DESC'                      => { 'content' => $DESC },
            'ATS_STANDBY_DEFAULT_VALUE' => { 'VT'      => { 'content' => $ATS_STANDBY_DEFAULT_VALUE } },
            'ATS_UPPER_LIMIT'           => { 'VT'      => { 'content' => $ATS_UPPER_LIMIT } },
            'ATS_CONV_LIMIT'            => { 'VT'      => { 'content' => $ATS_CONV_LIMIT } },
            'ATS_CONV_OFFSET'           => { 'VT'      => { 'content' => $ATS_CONV_OFFEST } },
            'ATS_CLASS'                 => { 'content' => $ATS_CLASS },
            'ATS_TEST_DEACTIVATED'      => { 'VT'      => { 'content' => $ATS_TEST_DEACTIVATED } },
            'ATS_CONV_FACTOR'           => { 'VT'      => { 'content' => $ATS_CONV_FACTOR } },
            'ATS_CONV_NORM'             => { 'VT'      => { 'content' => $ATS_CONV_NORM } },
            'ATS_LIMIT_TYPE_MASK'       => { 'VT'      => { 'content' => $ATS_LIMIT_TYPE_MASK } },
            'ATS_LOWER_LIMIT'           => { 'VT'      => { 'content' => $ATS_LOWER_LIMIT } },
            'ATS_COMPU_METHOD'          => { 'content' => $ATS_COMPU_METHOD }
        };
        return $return;
    }

    sub pushAVS {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    if ( $subelem eq 'AVS_ELEMENT' ) {
                        my $AVS_ELEMENT = delib_glbscripts_support::getAVS_ELEMENT($elem);
                        conf_process::Push( uc $whoami, [ "AVS", $subelem ], [$AVS_ELEMENT] )
                          if $AVS_ELEMENT ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {

                            conf_process::Log("Subelem: $subelem at avs element\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub getAVS_ELEMENT {
        my $ref                            = shift;
        my $AVS_ELEMENT_NAME               = "";
        my $DESC                           = "";
        my $AVS_NON_VOLATILE               = "";
        my $AVS_WRITEBACK_POSTDRIVE        = "";
        my $AVS_RESERVE_SPACE_FOR_VOLATILE = "";
        my $AVS_MEM_NAME                   = "";
        my $AVS_DATA_TYPE                  = "";
        my $AVS_ARRAY_COLUMN               = "";
        my $AVS_ARRAY_ROW                  = "";
        my $AVS_SET_FKT                    = "";
        my $AVS_GET_FKT                    = "";
        my $AVS_FIRSTINIT_VALUES           = "";
        my $AVS_REPLACE_LIST               = "";
        my $AVS_FIRSTINIT_LIST             = "";
        my $AVS_ACCESS_TYPE                = "";
        foreach my $elem (@$ref) {

            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'AVS_ELEMENT_NAME' ) {
                        $AVS_ELEMENT_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'DESC' ) {
                        $DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_NON_VOLATILE' ) {
                        $AVS_NON_VOLATILE = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_WRITEBACK_POSTDRIVE' ) {
                        $AVS_WRITEBACK_POSTDRIVE = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_MEM_NAME' ) {
                        $AVS_MEM_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_DATA_TYPE' ) {
                        $AVS_DATA_TYPE = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_ARRAY_COLUMN' ) {
                        $AVS_ARRAY_COLUMN = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_ARRAY_ROW' ) {
                        $AVS_ARRAY_ROW = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_SET_FKT' ) {
                        $AVS_SET_FKT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_GET_FKT' ) {
                        $AVS_GET_FKT = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_FIRSTINIT_VALUES' ) {
                        $AVS_FIRSTINIT_VALUES = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_FIRSTINIT_LIST' ) {
                        $AVS_FIRSTINIT_LIST = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_REPLACE_LIST' ) {
                        $AVS_REPLACE_LIST = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'AVS_ACCESS_TYPE' ) {
                        $AVS_ACCESS_TYPE = resolveCont( $array[1] );
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("\n\nunknown AVS element: $elem\n");
                            conf_process::Log( "with value: " . resolveCont( $array[1] ) . "\n" );
                        }
                    }
                }
            }
        }
        return {
            'AVS_ELEMENT_NAME'               => { 'content' => $AVS_ELEMENT_NAME },
            'DESC'                           => { 'content' => $DESC },
            'AVS_NON_VOLATILE'               => { 'content' => $AVS_NON_VOLATILE },
            'AVS_RESERVE_SPACE_FOR_VOLATILE' => { 'content' => $AVS_RESERVE_SPACE_FOR_VOLATILE },
            'AVS_WRITEBACK_POSTDRIVE'        => { 'content' => $AVS_WRITEBACK_POSTDRIVE },
            'AVS_MEM_NAME'                   => { 'content' => $AVS_MEM_NAME },
            'AVS_DATA_TYPE'                  => { 'content' => $AVS_DATA_TYPE },
            'AVS_ARRAY_COLUMN'               => { 'content' => $AVS_ARRAY_COLUMN },
            'AVS_ARRAY_ROW'                  => { 'content' => $AVS_ARRAY_ROW },
            'AVS_SET_FKT'                    => { 'content' => $AVS_SET_FKT },
            'AVS_GET_FKT'                    => { 'content' => $AVS_GET_FKT },
            'AVS_FIRSTINIT_VALUES'           => { 'content' => $AVS_FIRSTINIT_VALUES },
            'AVS_REPLACE_LIST'               => { 'content' => $AVS_REPLACE_LIST },
            'AVS_FIRSTINIT_LIST'             => { 'content' => $AVS_FIRSTINIT_LIST },
            'AVS_ACCESS_TYPE'                => { 'content' => $AVS_ACCESS_TYPE }
        };
    }

    sub pushOS {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH'
                        && exists( $$subelem{Cond} ) )
                    {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    if ( $subelem eq 'OS_PROCESS_REQUIRE' ) {
                        my $OS_ELEMENT = delib_glbscripts_support::getOS( $elem, $whoami, $confFileRef );
                        conf_process::Push( uc $whoami, [ "OS", $subelem ], [$OS_ELEMENT] )
                          if $OS_ELEMENT ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {

                            conf_process::Log("Subelem: $subelem at\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub getOS {
        my $ref                = shift;
        my $whoami             = shift;
        my $confFileRef        = shift;
        my $OS_PROCESS_REQUIRE = "";
        my @array              = @$ref;
        foreach my $elem (@array) {
            if ( ref($elem) eq 'HASH' && exists( $$elem{Cond} ) ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'HASH' && exists( $$elem{cont} ) ) {
                $OS_PROCESS_REQUIRE = $$elem{cont};
            }
            else {
                if (   $elem =~ /HASH/
                    || $elem =~ /ARRAY/
                    || $elem =~ /OS_PROCESS_REQUIRE/ )
                {

                    #ignore
                }
                else {
                    conf_process::Log("\n unknown OS element: $elem\n");
                    conf_process::Log( "with value: " . resolveCont( @$ref[1] ) . "\n" );
                }
            }
        }
        return {
            'content' => $OS_PROCESS_REQUIRE,
            'FileRef' => $confFileRef,
            'Module'  => $whoami
        };
    }

    sub getAltOS {
        my $ref                = shift;
        my $whoami             = shift;
        my $confFileRef        = shift;
        my $OS_PROCESS_REQUIRE = $ref->{OS_PROCESS_REQUIRE}->{cont};
        if ( defined $OS_PROCESS_REQUIRE ) {
            return {
                'content' => $OS_PROCESS_REQUIRE,
                'FileRef' => $confFileRef,
                'Module'  => $whoami
            };
        }
    }

    sub pushENGDA {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        my $subelem;
        my $ENGDA_ELEMENT;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        return "null" if ( &evalCond($condition) eq "false" );
                    }
                    elsif ( $subelem eq 'ENGDA_RT' ) {
                        $ENGDA_ELEMENT = delib_glbscripts_support::getENGDA($elem);
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {

                            conf_process::Log("Subelem: $subelem at ENGDA\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
                conf_process::Push( uc $whoami, [ "ENGDA", "ENGDA_RT" ], [$ENGDA_ELEMENT] )
                  if $ENGDA_ELEMENT ne "null";
            }
        }
    }

    sub getENGDA {
        my $ref                        = shift;
        my $whoami                     = shift;
        my $confFileRef                = shift;
        my $ENGDA_RT_NAME              = "";
        my $ENGDA_RT_DESC              = "";
        my $ENGDA_RT_OBD               = "";
        my $ENGDA_RT_RES               = "";
        my $ENGDA_ENGINE_RUNNING_CHECK = "";
        my $ENGDA_OVERRUN_CHECK        = "";
        my $ENGDA_RT_SIGNALS_SIGNAME   = "";
        my @signal;

        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'ENGDA_RT_NAME' ) {
                        $ENGDA_RT_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ENGDA_RT_DESC' ) {
                        $ENGDA_RT_DESC = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ENGDA_RT_OBD' ) {
                        $ENGDA_RT_OBD = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ENGDA_RT_RES' ) {
                        $ENGDA_RT_RES = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ENGDA_ENGINE_RUNNING_CHECK' ) {
                        $ENGDA_ENGINE_RUNNING_CHECK = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ENGDA_OVERRUN_CHECK' ) {
                        $ENGDA_OVERRUN_CHECK = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'ENGDA_RT_SIGNALS_INTERFACE' ) {
                        foreach my $elem (@array) {
                            if ( ref($elem) eq 'ARRAY' ) {
                                my @array = @$elem;
                                foreach my $elem (@array) {
                                    if ( $elem eq 'ENGDA_RT_SIGNALS_SIGNAME' ) {
                                        $ENGDA_RT_SIGNALS_SIGNAME = resolveCont( $array[1] );
                                    }
                                    else {
                                        if (   $elem =~ /HASH/
                                            || $elem =~ /ARRAY/ )
                                        {

                                            #ignore
                                        }
                                        else {
                                            conf_process::Log("\n\n\nunknown BYP_HOOK element: $elem \n");
                                        }
                                    }
                                }
                            }
                        }
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("\n\n\nunknown BYP element: $elem\n");
                            conf_process::Log( "with value: " . resolveCont( $array[1] ) . "\n" );
                        }
                    }
                }
            }
        }
        return {
            'Module'                     => $whoami,
            'FileRef'                    => $confFileRef,
            'ENGDA_RT_NAME'              => { content => $ENGDA_RT_NAME },
            'ENGDA_RT_DESC'              => { content => $ENGDA_RT_DESC },
            'ENGDA_RT_OBD'               => { content => $ENGDA_RT_OBD },
            'ENGDA_RT_RES'               => { content => $ENGDA_RT_RES },
            'ENGDA_ENGINE_RUNNING_CHECK' => { content => $ENGDA_ENGINE_RUNNING_CHECK },
            'ENGDA_OVERRUN_CHECK'        => { content => $ENGDA_OVERRUN_CHECK },
            'ENGDA_RT_SIGNALS_INTERFACE' => {
                'ENGDA_RT_SIGNALS_SIGNAME' => { content => $ENGDA_RT_SIGNALS_SIGNAME }
            }
        };
    }

    sub pushHBR {
        my $ref         = shift;
        my $whoami      = shift;
        my $confFileRef = shift;
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                foreach my $subelem (@$elem) {
                    if ( ref($subelem) eq 'HASH' ) {
                        my $condition = $$subelem{Cond};
                        last if ( &evalCond($condition) eq "false" );
                    }
                    if ( $subelem eq 'HBR_SIGNAL_REQUEST' ) {
                        my $HBR_SIGNAL_REQUEST = delib_glbscripts_support::getHBR_ELEMENT($elem);
                        conf_process::Push( uc $whoami, [ "HBR", $subelem ], [$HBR_SIGNAL_REQUEST] )
                          if $HBR_SIGNAL_REQUEST ne "null";
                    }
                    else {
                        if ( ref($subelem) ne 'ARRAY' ) {

                            conf_process::Log("Subelem: $subelem at HBR\n")
                              if ( ref($subelem) ne 'HASH' );
                        }
                    }
                }
            }
        }
    }

    sub getHBR_ELEMENT {
        my $ref             = shift;
        my $HBR_SIGNAL_NAME = "";
        my $HBR_SIGNAL_DESC = "";
        foreach my $elem (@$ref) {
            if ( ref($elem) eq 'HASH' ) {
                my $condition = $$elem{Cond};
                return "null" if ( &evalCond($condition) eq "false" );
            }
            elsif ( ref($elem) eq 'ARRAY' ) {
                my @array = @$elem;
                foreach my $elem (@array) {
                    if ( $elem eq 'HBR_SIGNAL_NAME' ) {
                        $HBR_SIGNAL_NAME = resolveCont( $array[1] );
                    }
                    elsif ( $elem eq 'HBR_SIGNAL_DESC' ) {
                        $HBR_SIGNAL_DESC = resolveCont( $array[1] );
                    }
                    else {
                        if ( $elem =~ /HASH/ || $elem =~ /ARRAY/ ) {

                            #ignore
                        }
                        else {
                            conf_process::Log("\n\nunknown HBR element: $elem\n");
                            conf_process::Log( "with value: " . resolveCont( $array[1] ) . "\n" );
                        }
                    }
                }
            }
        }
        if ( $HBR_SIGNAL_NAME eq "" ) {
            return "null";
        }
        my $return = {
            'HBR_SIGNAL_NAME' => { 'content' => $HBR_SIGNAL_NAME },
            'HBR_SIGNAL_DESC' => { 'content' => $HBR_SIGNAL_DESC }
        };
        return $return;
    }

    #sub push {
    #
    #	#delib_glbscripts_support::push("EEP", $whoami, $hashRef, $confFileRef);
    #	my $pushIntention = shift;
    #	my $whoami        = shift;
    #	my $hashRef       = shift;
    #	my $confFileRef   = shift;
    #
    #	$hashRef->{Module}  = $whoami;
    #	$hashRef->{FileRef} = $confFileRef;
    #	conf_process::Push( $whoami, [ $pushIntention, $pushIntention ],
    #		[$hashRef] );
    #}
    sub resolveCont {
        my $hashRef = shift;
        if ( ref($hashRef) ne 'HASH' ) {
            conf_process::Log("error: $hashRef not a HashRef\n")
              if $hashRef ne '';
            return "";
        }
        else {
            my %hash = %$hashRef;
            if ( exists $hash{'cont'} ) {
                return $hash{'cont'};
            }
            else {
                return "";
            }
        }
    }

    sub resolveATSCont {
        my $arrayRef = shift;
        if ( ref($arrayRef) eq 'ARRAY' ) {
            foreach my $elem (@$arrayRef) {
                if ( ref($elem) eq 'HASH' ) {
                    my %hash = %$elem;
                    return $hash{'cont'};
                }
            }
        }
        my $hashRef = $arrayRef;
        if ( ref($hashRef) ne 'HASH' ) {
            conf_process::Log("error: $hashRef not a HashRef at ats\n")
              if $hashRef ne '';
            return "";
        }
        else {
            my %hash = %$hashRef;
            return $hash{'cont'};
        }
    }

    sub mergeHash {
        my $targetHash   = shift;
        my $hashToInsert = shift;
        my $returnHash;
        $returnHash = { %$targetHash, %$hashToInsert };
        return $returnHash;
    }

    sub printHash {
        my $hashRef = shift;
        my %hash    = %$hashRef;
        foreach my $key ( keys %hash ) {
            print "key: $key -> val: $hash{$key} \n";
        }
    }

    sub printArray {
        my $arrRef = shift;
        my @array  = @$arrRef;
        foreach my $key (@array) {
            print "arraykey: $key \n";
        }
    }

    sub genFromLong {
        my $self_store_dir = shift;
        my $file           = shift;
        my $name           = shift;

        my $return = "";

        my $infile = $file;

        if ( -e $infile ) {
            my @lines = split( "\n", delib_glbscripts_support::readFile($infile, "iso-8859-1") );
            my $param = "";
            my $conf  = "";

            foreach my $line (@lines) {
                chomp $line;

                #todo ... check for content of array
                my @spl       = split( ";", $line );
                my $shortname = "";
                my $en        = "";
                my $de        = "";
                $shortname = $spl[0];
                $en        = $spl[1];
                $de        = $spl[2];
                my $shortname1 = "";
                my $shortname2 = "";
                my $shortname3 = "";
                my $tag        = "";

                if ( $shortname =~ /FId/ ) {
                    $tag = 'FId';
                }
                elsif ( $shortname =~ /DSQ/ ) {
                    $tag = 'DSQ';
                }
                elsif ( $shortname =~ /DFC/ ) {
                    $tag = 'DSQ';

                }

                if ( $shortname =~ /BXXX/ ) {
                    $shortname1 = $shortname;
                    $shortname1 =~ s/BXXX//;
                    $shortname2 = $shortname;
                    $shortname2 =~ s/BXXX/B1/;
                    $shortname3 = $shortname;
                    $shortname3 =~ s/BXXX/B2/;
                    $param = "
<CONF-ITEM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname1 . "</SHORT-NAME>
<CATEGORY>DSM_XDI_" . $tag . "</CATEGORY>
</CONF-ITEM>
<CONF-ITEM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname2 . "</SHORT-NAME>
<CATEGORY>DSM_XDI_" . $tag . "</CATEGORY>
</CONF-ITEM>
<CONF-ITEM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname3 . "</SHORT-NAME>
<CATEGORY>DSM_XDI_" . $tag . "</CATEGORY>
</CONF-ITEM>";

                }
                else {
                    $param = "
<CONF-ITEM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</CONF-ITEM>";
                }
                $param =~ s/PrfXXX/$name/g;
                $param =~ s/module/$name/g;
                $conf .= $param;
                $param = "";

            }
            if ( $conf ne "" ) {
                return $conf;
            }
            else {
                return "";
            }

        }

    }

    sub genFromConf {
        my $self_store_dir = shift;
        my $file           = shift;
        my $name           = shift;
        my $return         = "";

        if ( -e $file ) {
            open( IN, "< $file" ) || print "Cant find $file";
            local $/ = "\n";
            my @lines      = <IN>;
            my $counter    = -1;
            my $en         = "";
            my $de         = "";
            my $tag        = "";
            my $shortname  = "";
            my $shortname1 = "";
            my $shortname2 = "";
            my $shortname3 = "";
            my $end        = 0;
            my $param      = "";
            my @cat        = ( "DSM_FID<", "DSM_DFC<", "DSM_DSQ<" );
            my $conf       = "";
            my $csv_dummy  = "";
            my $inCONF     = 0;

            foreach my $line (@lines) {

                if ( $line ne "" ) {
                    if ( $line =~ /<!--<LONG-NAME/ ) {
                        $inCONF = 1;
                        $de     = extractGerman($line);
                        $en     = extractEnglish($line);
                    }
                    if ( $line =~ /<\/SHORT-NAME>/ ) {
                        my $dummy = getElement($line) . "<";
                        foreach my $elem (@cat) {
                            if ( $elem eq $dummy ) {
                                $tag = $dummy;
                                last;
                            }
                        }
                        $dummy = "";
                    }
                    if ( $line =~ /<VT>/ && $inCONF == 1 ) {
                        $shortname = getElement($line);
                        if ( $de ne "" || $en ne "" ) {
                            if ( $shortname =~ /BXX/ ) {
                                $shortname1 = $shortname;
                                $shortname1 =~ s/BXX//;
                                $shortname2 = $shortname;
                                $shortname2 =~ s/BXX/B1/;
                                $shortname3 = $shortname;
                                $shortname3 =~ s/BXX/B2/;
                                $param = "
<CONF-ITEM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname1 . "</SHORT-NAME>
<CATEGORY>" . $tag . "/CATEGORY>
</CONF-ITEM>
<CONF-ITEM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname2 . "</SHORT-NAME>
<CATEGORY>" . $tag . "/CATEGORY>
</CONF-ITEM>
<CONF-ITEM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname3 . "</SHORT-NAME>
<CATEGORY>" . $tag . "/CATEGORY>
</CONF-ITEM>";
                                $csv_dummy .=
                                    $tag . ";"
                                  . $shortname1 . ";"
                                  . $de . ";"
                                  . $en . ";\n"
                                  . $tag . ";"
                                  . $shortname2 . ";"
                                  . $de . ";"
                                  . $en . ";\n"
                                  . $tag . ";"
                                  . $shortname3 . ";"
                                  . $de . ";"
                                  . $en . ";\n";
                            }
                            else {
                                $param = "
<CONF-ITEM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname . "</SHORT-NAME>
<CATEGORY>" . $tag . "/CATEGORY>
</CONF-ITEM>";
                                $csv_dummy .= $tag . ";" . $shortname . ";" . $de . ";" . $en . ";\n";
                            }
                        }
                        $conf .= $param;
                        $param  = "";
                        $inCONF = 0;
                    }
                }
            }
            close(IN);
            writeFile( $self_store_dir . "delib_pavala_out.csv", $csv_dummy );
            $conf =~ s/module/$name/g;
            $return .= $conf;
            return $return;
        }
        else {
            return "";
        }
    }

    sub genFromPav {
        my $file   = shift;
        my $pfad   = shift;
        my $return = "";
        open( IN, "< $file" ) || print "Cant find $file";
        local $/ = "\n";
        my @lines = <IN>;
        close(IN);
        my $counter        = -1;
        my $en             = "";
        my $de             = "";
        my $shortname      = "";
        my $shortname1     = "";
        my $shortname2     = "";
        my $shortname3     = "";
        my $isStructure    = 0;
        my $inBlock        = 0;
        my $inStruct       = 0;
        my $BlockFinished  = 0;
        my $StructFinished = 0;
        my @block          = "";
        my @struct         = "";
        my $classin        = "";
        my $calprm         = "";
        my $swvar          = "";

        foreach my $line (@lines) {

            if ( ( $line =~ m/<LONG-NAME/ )
                && $inStruct == 0 )
            {
                $inBlock = 1;
            }
            elsif ( ( $line =~ m/<\/SW-VARIABLE>/ || $line =~ m/<\/SW-CALPRM>/ )
                && $inStruct == 0 )
            {
                $inBlock       = 0;
                $BlockFinished = 1;
            }

            #STRUCT
            elsif ($line =~ m/<SW-CLASS-INSTANCE\s*.*>/
                || $line =~ m/<SW-CLASS-INSTANCE>/
                || $line =~ m/<SW-CLASS\s*.*>/ )
            {
                $inStruct = 1;
            }
            elsif ($line =~ m/<\/SW-CLASS-INSTANCE\s*>/
                || $line =~ m/<\/SW-CLASS-INSTANCE>/
                || $line =~ m/<\/SW-CLASS\s*>/ )
            {
                $inStruct       = 0;
                $StructFinished = 1;
            }
            if ( $inBlock == 1 ) {
                push @block, $line;
            }
            if ( $BlockFinished == 1 ) {
                my $temp = "";
                $temp = examine( \@block, $pfad );
                if ( $temp =~ /<SW-VARIABLE/ ) {
                    $swvar .= $temp;
                }
                elsif ( $temp =~ /<SW-CALPRM/ ) {
                    $calprm .= $temp;
                }
                @block         = "";
                $BlockFinished = 0;
            }
            if ( $inStruct == 1 ) {
                push @struct, $line;
            }
            if ( $StructFinished == 1 ) {
                $classin .= examineStruct( \@struct, $pfad );
                @struct         = "";
                $StructFinished = 0;
            }
        }
        $return .= "
<SW-VARIABLES>" . $swvar . "
</SW-VARIABLES>
<SW-CALPRMS>" . $calprm . "
</SW-CALPRMS>
<SW-CLASS-INSTANCES>" . $classin . "
</SW-CLASS-INSTANCES>";
        return $return;
    }

    # sub examine
    #
    # This function examines a given block of
    # lines and extracts the longname and the shortname
    # with the according tags into the cvs-file
    #
    #   @param  block to examine (@block)
    #   @return no return value
    #
    sub examine {
        my $blockref       = shift;
        my @BlockToExamine = @$blockref;
        my $param          = "";
        my $en             = "";
        my $de             = "";
        my $shortname      = "";
        my $shortname1     = "";
        my $shortname2     = "";
        my $shortname3     = "";
        my $tag;
        my $return = ();

        foreach my $temp_line (@BlockToExamine) {
### suche nach dem ersten vorkommen von e_: denn darin befindet sich der longname
            if ( $temp_line =~ m/e_:/ ) {
### herausschneiden des longnames in englisch
                $en = extractEnglish($temp_line);
### herausschneiden des longnames in deutsch
                $de = extractGerman($temp_line);
            }
            if ( $temp_line =~ m/SHORT-NAME/ ) {
                $shortname = getElement($temp_line);
            }
            if ( $temp_line =~ m/<CATEGORY>/ ) {
                $tag = getElement($temp_line);
                if (   $shortname =~ /\_C/
                    || $shortname =~ /\_MAP/
                    || $shortname =~ /\_CUR/
                    || $shortname =~ /\_CA/ )
                {
                    if ( $shortname =~ /BXX/ ) {
                        $shortname1 = $shortname;
                        $shortname1 =~ s/BXX//;
                        $shortname2 = $shortname;
                        $shortname2 =~ s/BXX/B1/;
                        $shortname3 = $shortname;
                        $shortname3 =~ s/BXX/B2/;
                        $param = "
<SW-CALPRM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname1 . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-CALPRM>
<SW-CALPRM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname2 . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-CALPRM>
<SW-CALPRM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname3 . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-CALPRM>";
                    }
                    else {
                        $param = "
<SW-CALPRM>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-CALPRM>";
                    }
                }
                else {
                    if ( $shortname =~ /BXX/ ) {
                        $shortname1 = $shortname;
                        $shortname1 =~ s/BXX//;
                        $shortname2 = $shortname;
                        $shortname2 =~ s/BXX/B1/;
                        $shortname3 = $shortname;
                        $shortname3 =~ s/BXX/B2/;
                        $param = "
<SW-VARIABLE>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname1 . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-VARIABLE>
<SW-VARIABLE>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname2 . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-VARIABLE>
<SW-VARIABLE>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname3 . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-VARIABLE>";
                    }
                    else {
                        $param = "
<SW-VARIABLE>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-VARIABLE>";
                    }
                }
                $return .= $param;
                $param = "";
                $tag   = "";
            }
        }
        return $return;
    }

    # sub examineStruct
    #
    # This function examines a given Struct and extracts the
    # longname and the shortname of the found element. Then it
    # prints this short and longname with the according tags into
    # the cvs-file
    #
    #   @param  struct to examine (@struct)
    #   @return no return value
    #
    sub examineStruct {
        my $struct_ref = shift;
        my $return     = ();
        my $tag        = "";

        #herausfinden welcher Typ
        my @BlockToExamine = @$struct_ref;
        my $param          = "";
        my $en             = "";
        my $de             = "";
        my $shortname      = "";
        my $shortname1     = "";
        my $shortname2     = "";
        my $shortname3     = "";
        foreach my $temp_line (@BlockToExamine) {
### suche nach dem ersten vorkommen von e_: denn darin befindet sich der longname
            if ( $temp_line =~ m/e_:/ ) {
#### herausschneiden des longnames in englisch
                $en = extractEnglish($temp_line);
### herausschneiden des longnames in deutsch
                $de = extractGerman($temp_line);
            }
            if ( $temp_line =~ m/SHORT-NAME/ ) {
                $shortname = getElement($temp_line);
            }
            if ( $temp_line =~ m/<CATEGORY>/ ) {
                $tag = getElement($temp_line);
                if ( $shortname =~ /BXX/ ) {
                    $shortname1 = $shortname;
                    $shortname1 =~ s/BXX//;
                    $shortname2 = $shortname;
                    $shortname2 =~ s/BXX/B1/;
                    $shortname3 = $shortname;
                    $shortname3 =~ s/BXX/B2/;
                    $param = "
<SW-CLASS-INSTANCE>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname1 . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-CLASS-INSTANCE>
<SW-CLASS-INSTANCE>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname2 . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-CLASS-INSTANCE>
<SW-CLASS-INSTANCE>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname3 . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-CLASS-INSTANCE>";
                }
                else {
                    $param = "
<SW-CLASS-INSTANCE>
<LONG-NAME>
<L-4 L=\"DE\">" . $de . "</L-4>
<L-4 L=\"EN\">" . $en . "</L-4>
<L-4 L=\"FR\">" . "</L-4>
<L-4 L=\"IT\">" . "</L-4>
</LONG-NAME>
<SHORT-NAME>" . $shortname . "</SHORT-NAME>
<CATEGORY>" . $tag . "</CATEGORY>
</SW-CLASS-INSTANCE>";
                }
                $return .= $param;
                $param = "";
                $tag   = "";
            }
        }
        return $return;
    }

    # sub extractEnglish
    #
    # This function extracts the english longname of a given line
    #
    #   @param  line to extract longname
    #   @return longname
    #
    sub extractEnglish {
        my $temp_line_ = shift;
        $temp_line_ =~ s/.*e_://;
        $temp_line_ =~ s/:_e.*//;
        $temp_line_ =~ s/^[\s\t]+//;
        chomp $temp_line_;
        return $temp_line_;
    }

    # sub extractGerman
    #
    # This function extracts the german longname of a given line
    #
    #   @param  line to extract longname
    #   @return longname
    #
    sub extractGerman {
        my $temp_line = shift;
        $temp_line =~ s/.*d_://;
        $temp_line =~ s/:_d.*//;
        $temp_line =~ s/^[\s\t]+//;
        chomp $temp_line;
        return $temp_line;
    }

    # sub getElement
    #
    # This function cuts the Element out of its surrounding xml-tags
    #
    #	@param	line with element in it
    # 	@return element
    #
    sub getElement {
        my $temp_line_ = $_[0];
        $temp_line_ =~ s/.*<SHORT-NAME>//;
        $temp_line_ =~ s/.*<SW-VARIABLE-REF>//;
        $temp_line_ =~ s/.*<SW-IMPL-POLICY>//;
        $temp_line_ =~ s/.*<SW-SERVICE-REF>//;
        $temp_line_ =~ s/.*<CATEGORY>//;
        $temp_line_ =~ s/.*<SW-CODE-SYNTAX-REF>//;
        $temp_line_ =~ s/.*<SW-SYSTEMCONST-PHYS-REF>//;
        $temp_line_ =~ s/.*<SW-SYSTEMCONST-CODED-REF>//;
        $temp_line_ =~ s/.*<VF>//;
        $temp_line_ =~ s/.*<VT>//;
        $temp_line_ =~ s/<SW-DATA-CONSTR-REF>//;
        $temp_line_ =~ s/<SW-CLASS-REF>//;
        $temp_line_ =~ s/<SW-CLASS-INSTANCE-REF>//;
        $temp_line_ =~ s/<SW-COMPU-METHOD-REF>//;
        $temp_line_ =~ s/.*<SW-CALPRM-PROTOTYPE-REF>//;
        $temp_line_ =~ s/.*<SW-CALPRM-REF>//;
        $temp_line_ =~ s/<.*//;
        $temp_line_ = &lineCleaner($temp_line_);
        return $temp_line_;
    }

    sub mergeDocuParts {
        my $tag   = shift;
        my $docus = shift;
        my $out   = "";
        foreach my $docu (@$docus) {
            my $copy = $docu;
            $copy =~ s/.*<$tag>(.*)<\/$tag>.*/$1/s;
            $out .= $copy;
        }
        return $out;
    }

    sub getAllImagerShortnames {
        return @imager;
    }
##### ASCET IMAGER PARSER
    my $component = 'Component';
    my $view      = 'View';
    my $graphic   = 'Graphic';
    my $hierarchy = 'hierarchyPath';
    my $file      = 'File';
    my $viewvalue = 'EXTERNAL';
    my $foldername;
    my %stat       = ( $component, "false", $view, "false", $graphic, "false" );
    my %elemhash   = ();
    my %resulthash = ();

    sub parseAIMG {
        my $manifest = shift;
        $foldername = shift;
        my $AIMGparser = XML::Parser->new(
            Handlers => {
                Start => \&AIMGstart,
                End   => \&AIMGend
            }
        );
        $AIMGparser->parse($manifest);
        return %resulthash;
    }

    sub AIMGstart {
        my ( $expat, $element, %attrs ) = @_;
        if ( $stat{$component} eq "false" ) {
            if ( $element eq $component ) {
                $stat{$element}       = "true";
                $elemhash{$component} = $attrs{'name'};
            }
        }
        elsif ( $stat{$view} eq "false" ) {
            if ( $element eq $view ) {
                if ( $attrs{'name'} eq $viewvalue ) {
                    $stat{$element} = "true";
                }
            }
        }
        elsif ( $stat{$graphic} eq "false" ) {
            if ( $element eq $graphic ) {
                $stat{$element}       = "true";
                $elemhash{$graphic}   = $attrs{'name'};
                $elemhash{$hierarchy} = $attrs{$hierarchy};
            }
        }
        else {
            if ( $element eq $file ) {
                my $hierarchyconverted = $elemhash{$hierarchy};
                $hierarchyconverted =~ s/\//\./g;
                my $key = $elemhash{$component} . "." . $elemhash{$graphic} . $hierarchyconverted;
                $resulthash{$key} = $foldername . "/" . $attrs{'name'};
            }
        }
    }

    sub AIMGend {
        my ( $expat, $element, %attrs ) = @_;
        if ( $stat{$component} eq "true" ) {
            if ( $element eq $component ) {
                $stat{$element} = "false";
                delete $elemhash{$component};
            }
        }
        if ( $stat{$view} eq "true" ) {
            if ( $element eq $view ) {
                $stat{$element} = "false";
            }
        }
        if ( $stat{$graphic} eq "true" ) {
            if ( $element eq $graphic ) {
                $stat{$element} = "false";
                delete $elemhash{$graphic};
                delete $elemhash{$hierarchy};
            }
        }
    }

    sub pushContent {
        my $confRef     = shift;
        my $confFileRef = shift;
        my $selfparam   = shift;
        my $name        = $selfparam->{'name'};
        my $parrent     = $selfparam->{'parrent'};
        my @testarray   = @$confRef[0];
        @testarray = @{ $testarray[0] };
        foreach my $elem (@testarray) {

            if ( ref($elem) eq 'ARRAY' ) {
                if ( $$elem[0] eq 'EEP' ) {
                    delib_glbscripts_support::pushEEP( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'DSM' ) {
                    delib_glbscripts_support::pushDSM( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'AVS' ) {
                    delib_glbscripts_support::pushAVS( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'ATS' ) {
                    delib_glbscripts_support::pushATS( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'DIO' ) {
                    delib_glbscripts_support::pushDIO( $elem, $parrent, $confFileRef, $selfparam )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'PWMOUT' ) {
                    delib_glbscripts_support::pushPWMOUT( $elem, $parrent, $confFileRef, $selfparam )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'PWMIN' ) {
                    delib_glbscripts_support::pushPWMIN( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'BYP' ) {
                    delib_glbscripts_support::pushBYP( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'ETC' ) {
                    delib_glbscripts_support::pushETC( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'OS' ) {
                    delib_glbscripts_support::pushOS( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'ENGDA' ) {
                    delib_glbscripts_support::pushENGDA( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'HBR' ) {
                    delib_glbscripts_support::pushHBR( $elem, $parrent, $confFileRef )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'DSM_XDI' ) {
                    delib_glbscripts_support::pushDSM_XDI( $elem, $parrent, $confFileRef, $name )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                elsif ( $$elem[0] eq 'DIAXDI' ) {
                    delib_glbscripts_support::pushDIAXDI( $elem, $parrent, $confFileRef, $name )
                      if conf_process::IsModuleExistent( $$elem[0] ) eq 1;
                }
                else {
                    print "new Pushabel element: $$elem[0]\n";
                }
            }
        }
    }

    sub getAvailableFeatures {
        my $whoami         = shift;
        my $self_store_dir = shift;
        my $dtd            = shift;
        my @featureList    = ();
        my @dtdFile        = ();
        conf_process::Log("open $dtd\n");
        open( DTD, "< $dtd" )
          or conf_process::Exit( "\nERROR ($whoami)\n" . "Template file $dtd not existing" );
        {
            local $/ = "\n";
            @dtdFile = <DTD>;
            close(DTD);
        }
        foreach my $line (@dtdFile) {
            $line = delib_glbscripts_support::lineCleaner($line);
            if ( $line =~ /_FEAT$/ ) {
                push @featureList, $line;
                conf_process::Log("feature:$line\n");
            }
        }
        return \@featureList;
    }

    sub readFile {
        my $file = shift;
        my $readencoding = shift;
        my $filecontent;
        if (! defined $readencoding) {
            open( FILE, "< $file" ) || reportError("DANGER! Cannot read $file file! ");

            conf_process::Log("read $file\n");
            local $/;
            $filecontent = <FILE>;
            close(FILE);
        } else {
            open( FILE, "< :raw", $file ) || reportError("DANGER! Cannot read $file file! ");
            conf_process::Log("read $file\n");
            local $/;
            $filecontent = <FILE>;
            close(FILE);
            $filecontent = decode($readencoding, $filecontent);
            $filecontent =~ s/\r\n/\n/g;
        }
        return $filecontent;
    }

    sub reportError {
        my $dieString = shift;

        my $extDieString = "";

        my @call = ();

        @call = caller(0);

        $extDieString = "\n>>> $call[1] aborted !!!\n\n" . "$dieString\n\n" . ">>> abort location:\n";
        $extDieString .= "        func: $call[3]\n" . "        file: $call[1]\n" . "        line: $call[2]\n\n";

        @call = caller(1);
        $extDieString .= "    call history:\n" . "        func: $call[3]\n" . "        file: $call[1]\n" . "        line: $call[2]\n\n" if ( defined $call[1] );
        @call = caller(2);
        $extDieString .= "        func: $call[3]\n" . "        file: $call[1]\n" . "        line: $call[2]\n\n" if ( defined $call[1] );
        @call = caller(3);
        $extDieString .= "        func: $call[3]\n" . "        file: $call[1]\n" . "        line: $call[2]\n\n" if ( defined $call[1] );

        print $extDieString;

    }

##############################
    # read the all files and folders of the shifted directory
    #
    # returns the directory as an array
###############
    sub readDir {
        my $dir = shift;
        opendir( DIR, "$dir" );
        my @dircontent = readdir(DIR) or die "Can't readd $dir directory!!\n";
        closedir(DIR);

        return @dircontent;
    }

##############################
    # writes the shifted content into the given file
    #
    # returns the file path as a string
###############
    sub writeFile {
        my $file    = shift;
        my $content = shift;
        my $writeencoding=shift;

        my $enable = 0;

        if (! defined $writeencoding){
            open( FILE, "> $file" ) or $enable = 1;

            if ( $enable eq 0 ) {
                conf_process::Log("write $file\n");
                print FILE $content;
            }
            else {
                print "Warning!!! Not able to write file $file because of write protection!\n";
                conf_process::Log("Warning!!! Not able to write file $file because of write protection!\n");
            }
            close(FILE);
        } else {
            open( FILE, "> :raw", $file ) or $enable = 1;

            if ( $enable eq 0 ) {
                conf_process::Log("write $file\n");
                $content=encode($writeencoding, $content);
                print FILE $content;
            }
            else {
                print "Warning!!! Not able to write file $file because of write protection!\n";
                conf_process::Log("Warning!!! Not able to write file $file because of write protection!\n");
            }
            close(FILE);
        }

        return $file;
    }

    sub cleanRef {
        my $string = shift;
        $string =~ s/<SW-SYSTEMCONST-CODED-REF>//g;
        $string =~ s/<\/SW-SYSTEMCONST-CODED-REF>//g;
        return $string;
    }

    sub buildLongnames {
        my $file    = shift;
        my $element = shift;
        my %delib_longnames;
        my @lines = split( "\n", delib_glbscripts_support::readFile($file, "iso-8859-1") );

        foreach my $line (@lines) {
            my $wob1b2 = $line;
            my $wb1    = $line;
            my $wb2    = $line;
            $wob1b2 =~ s/BXXX//;
            $wb1 =~ s/BXXX/B1/;
            $wb2 =~ s/BXXX/B2/;
            $wob1b2 =~ s/PrfXXX/$element->{Name}/;
            $wb1 =~ s/PrfXXX/$element->{Name}/;
            $wb2 =~ s/PrfXXX/$element->{Name}/;
            my @array = split( ";", $wob1b2 );
            $array[0] =~ s/\s+$//;
            $array[1] =~ s/\s+$//;
            $array[2] =~ s/\s+$//;
            $delib_longnames{ $array[0] } = {
                'EN' => $array[1],
                'DE' => $array[2]
            };
            @array = split( ";", $wb1 );
            $array[0] =~ s/\s+$//;
            $array[1] =~ s/\s+$//;
            $array[2] =~ s/\s+$//;
            $delib_longnames{ $array[0] } = {
                'EN' => $array[1],
                'DE' => $array[2]
            };
            @array = split( ";", $wb2 );
            $array[0] =~ s/\s+$//;
            $array[1] =~ s/\s+$//;
            $array[2] =~ s/\s+$//;
            $delib_longnames{ $array[0] } = {
                'EN' => $array[1],
                'DE' => $array[2]
            };
        }
        return \%delib_longnames;
    }

    sub writePavala {
        my $self_store_dir = shift;
        my $file           = shift;
        my $pavast         = shift;
        my $Name           = shift;
        my $longn          = shift;
        my $pavala_cont    = "<?xml version=\"1.0\" encoding=\"iso-8859-1\"?>
<!DOCTYPE MSRSW PUBLIC \"-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:ML:MSRSW.DTD//EN\" \"msrsw_v222_rb17.xml.ml.dtd\">
";
        $pavala_cont .= "<MSRSW>
<CATEGORY>PaVaLa</CATEGORY>
<SW-SYSTEMS>
<SW-SYSTEM>
<SHORT-NAME>MEDC17</SHORT-NAME>
<CONF-SPEC>
 <CONF-ITEMS>
";

        if ( -e $file ) {
            $pavala_cont .= delib_glbscripts_support::genFromConf( $self_store_dir, $file, $Name );
        }
        my $longnamesfile = $self_store_dir . $longn;
        if ( -e $longnamesfile ) {
            $pavala_cont .= delib_glbscripts_support::genFromLong( $self_store_dir, $longnamesfile, $Name );
        }
        $pavala_cont .= "
		</CONF-ITEMS>
</CONF-SPEC>
<SW-DATA-DICTIONARY-SPEC>";
        my $pavastfile = $self_store_dir . "Temp/" . $pavast;
        if ( -e $pavastfile ) {
            $pavala_cont .= delib_glbscripts_support::genFromPav($pavastfile);
        }
        $pavala_cont .= "
</SW-DATA-DICTIONARY-SPEC>
<SW-COMPONENT-SPEC>
<SW-COMPONENTS>
<SW-FEATURE>
<LONG-NAME>
<L-4 L=\"DE\">de:DELib_$Name</L-4>
<L-4 L=\"EN\">en:DELib_$Name</L-4>
<L-4 L=\"FR\">fr:</L-4>
<L-4 L=\"IT\">it:</L-4>
</LONG-NAME>
<SHORT-NAME>DELib_$Name</SHORT-NAME>
<CATEGORY>STC</CATEGORY>
</SW-FEATURE>
</SW-COMPONENTS>
</SW-COMPONENT-SPEC>
</SW-SYSTEM>
</SW-SYSTEMS>
</MSRSW>";
        return $pavala_cont;
    }

    sub processFile {
        my $file           = shift;
        my $selfparam      = shift;
        my $doNotCleanRef  = shift;
        my $self_store_dir = $selfparam->{'self_store_dir'};
        my $element        = $selfparam->{'element'};
        my $parrent        = $selfparam->{'parrent'};
        my $whoami         = $selfparam->{'whoami'};
        my $colFeats       = $selfparam->{'col_feat'};
        my $filecontent    = delib_glbscripts_support::readFile($file);
        if ( !defined $doNotCleanRef ) {

            $filecontent = delib_glbscripts_support::cleanRef($filecontent);
        }
        $rootRef     = delib_glbscripts_support::getXML($filecontent);
        $filecontent = delib_glbscripts_support::XMLToString($rootRef);
        $filecontent = delib_glbscripts_support::replace( $filecontent, $element, $colFeats, $file );
        return $filecontent;
    }

    sub replaceBXXXWithAndSetB1B2 {
        my $content = shift;
        my $repval  = shift;
        $content = delib_glbscripts_support::replaceBXXXWith( $content, $repval );
        $content = delib_glbscripts_support::setB1B2($content);
        return $content;
    }

    sub convertAndPush {
        my $filecontent = shift;
        my $file        = shift;
        my $selfparam   = shift;
        my $confRef     = delib_glbscripts_support::confdata2conf($filecontent);
        delib_glbscripts_support::pushContent( $confRef, $file, $selfparam );
    }

    sub writeDebugAndPush {
        my $file        = shift;
        my $filecontent = shift;
        my $selfparam   = shift;
        delib_glbscripts_support::writeFile( $file, $filecontent );
        delib_glbscripts_support::convertAndPush( $filecontent, $file, $selfparam );
    }

    sub replaceWriteAndPush {
        my $filecontent    = shift;
        my $selfparam      = shift;
        my $repval         = shift;
        my $fnamepart      = shift;
        my $self_store_dir = $selfparam->{'self_store_dir'};
        my $element        = $selfparam->{'element'};
        my $parrent        = $selfparam->{'parrent'};
        my $whoami         = $selfparam->{'whoami'};
        my $colFeats       = $selfparam->{'col_feat'};
        $filecontent = delib_glbscripts_support::replaceBXXXWithAndSetB1B2( $filecontent, $repval );
        my $file = $self_store_dir . "Temp/" . $element->{name} . "_" . lc $whoami . $repval . "_" . $fnamepart . ".xml";
        delib_glbscripts_support::writeDebugAndPush( $file, $filecontent, $selfparam );
    }

    sub UpdateLongnamesForDSM {
        my $selfparam = shift;

        my $shortcut       = $selfparam->{'shortcut'};
        my $self_store_dir = $selfparam->{'self_store_dir'};
        my $element        = $selfparam->{'element'};
        my $infile         = "delib_" . $shortcut . "_longnames.rt";
        if ( -e $self_store_dir . $infile ) {
            my $delib_longnamesRef = delib_glbscripts_support::buildLongnames( "$self_store_dir$infile", $element );
            my %delib_longnames = %$delib_longnamesRef;

            foreach my $shortname ( keys %delib_longnames ) {
                if ( exists &conf_process::UpdateLongName ) {
                    &conf_process::UpdateLongName( $shortname, $delib_longnames{$shortname} );
                }
            }
        }
    }

    sub writeAndRegister {
        my $filecontent       = shift;
        my $selfparam         = shift;
        my $gen_pavast_target = shift;
        my $repval            = shift;
        my $self_store_dir    = $selfparam->{'self_store_dir'};
        my $element           = $selfparam->{'element'};
        my $parrent           = $selfparam->{'parrent'};
        my $whoami            = $selfparam->{'whoami'};
        my $colFeats          = $selfparam->{'col_feat'};
        my $ShortCut          = $selfparam->{'ShortCut'};

        my $containername = "DELib_" . $element->{Name} . "_" . $ShortCut;

        $filecontent = delib_glbscripts_support::replaceBXXXWithAndSetB1B2( $filecontent, $repval );
        my $filename = "$element->{name}" . $repval . "_" . lc $whoami . "_auto_pavast.xml";
        my $file     = $gen_pavast_target . $filename;
        delib_glbscripts_support::writeFile( $file, $filecontent );
        conf_process::RegisterDynamicArtifact( 'GEN_PAVAST_TARGET', $filename, 'PAVAST', $containername, 'FC', lc $whoami . "_process" );
        $file = $self_store_dir . "Temp/" . $filename;
        delib_glbscripts_support::writeFile( $file, $filecontent );
    }

    sub writeAndRegisterPavala {
        my $file      = shift;
        my $selfparam = shift;

        my $element           = $selfparam->{'element'};
        my $self_store_dir    = $selfparam->{'self_store_dir'};
        my $gen_pavala_target = $selfparam->{'gen_pavala_target'};
        my $parrent           = $selfparam->{'parrent'};
        my $whoami            = $selfparam->{'whoami'};
        my $colFeats          = $selfparam->{'col_feat'};
        my $ShortCut          = $selfparam->{'ShortCut'};

        my $containername = "DELib_" . $element->{Name} . "_" . $ShortCut;

        my $filecontent = delib_glbscripts_support::writePavala( $self_store_dir, $file, $element->{name} . "_" . lc $whoami . "_auto_pavast.xml", $element->{Name}, lc $whoami . "_longnames.rt" );
        $file = $gen_pavala_target . lc $whoami . "_" . $element->{name} . "_auto_pavala.xml";
        delib_glbscripts_support::writeFile( $file, $filecontent, "iso-8859-1" );
        conf_process::RegisterDynamicArtifact( 'GEN_PAVALA_TARGET', lc $whoami . "_" . "$element->{name}_auto_pavala.xml", 'PAVALA', $containername, 'FC', lc $whoami . "_process" );
    }

    sub fillCTHT {
        my $self_store_dir = shift;
        my $array          = shift;
        my $shortcut       = shift;
        opendir( DIR, "$self_store_dir" );
        foreach my $file ( readdir(DIR) ) {
            if (   $file =~ /\.ct$/
                || $file =~ /\.ht$/ && $file =~ /$shortcut/ )
            {
                push @$array, $self_store_dir . $file;
            }
        }
    }

    sub genPavast {
        my $file      = shift;
        my $selfparam = shift;

        my $gen_pavast_target = $selfparam->{'gen_pavast_target'};
        my $self_store_dir    = $selfparam->{'self_store_dir'};
        my $element           = $selfparam->{'element'};
        my $parrent           = $selfparam->{'parrent'};
        my $whoami            = $selfparam->{'whoami'};
        my $colFeats          = $selfparam->{'col_feat'};
        my %selfparam         = %$selfparam;
        my $filecontent       = delib_glbscripts_support::processFile( $file, \%selfparam );

        if ( !defined $element->{TWINFLOW_FEAT} ) {
            conf_process::Log("no twinflow at $element");
            $element->{TWINFLOW_FEAT} = 0;
        }
        if ( $element->{TWINFLOW_FEAT} eq 0 ) {
            delib_glbscripts_support::writeAndRegister( $filecontent, \%selfparam, $gen_pavast_target, '' );
        }
        elsif ( $element->{TWINFLOW_FEAT} eq 1 ) {
            my $sourceFile = $filecontent;
            $filecontent = $sourceFile;
            delib_glbscripts_support::writeAndRegister( $filecontent, \%selfparam, $gen_pavast_target, 'B1' );
            $filecontent = $sourceFile;
            delib_glbscripts_support::writeAndRegister( $filecontent, \%selfparam, $gen_pavast_target, 'B2' );
        }
    }

    sub pushConfiguration {
        my $file           = shift;
        my $selfparam      = shift;
        my $type           = shift;
        my $self_store_dir = $selfparam->{'self_store_dir'};
        my $element        = $selfparam->{'element'};
        my $parrent        = $selfparam->{'parrent'};
        my $whoami         = $selfparam->{'whoami'};
        my $colFeats       = $selfparam->{'col_feat'};
        my %selfparam      = %$selfparam;
        my $filecontent    = delib_glbscripts_support::processFile( $file, \%selfparam );
        if ( !defined $element->{TWINFLOW_FEAT} ) {
            $element->{TWINFLOW_FEAT} = 0;
        }
        if ( $element->{TWINFLOW_FEAT} eq 0 ) {
            if ( $element->{Name} eq "PrfXXX" ) {
                delib_glbscripts_support::replaceWriteAndPush( $filecontent, \%selfparam, 'BXXX', $type );
            }
            else {
                delib_glbscripts_support::replaceWriteAndPush( $filecontent, \%selfparam, '', $type );
            }
        }
        elsif ( $element->{TWINFLOW_FEAT} eq 1 ) {
            my $b2conffile = $filecontent;
            delib_glbscripts_support::replaceWriteAndPush( $filecontent, \%selfparam, 'B1', $type );

            #replacements
            $filecontent = $b2conffile;
            delib_glbscripts_support::replaceWriteAndPush( $filecontent, \%selfparam, 'B2', $type );
        }
    }

    sub genCHFile {
        my $filearray           = shift;
        my $defines             = shift;
        my $selfparam           = shift;
        my $self_store_dir      = $selfparam->{'self_store_dir'};
        my $element             = $selfparam->{'element'};
        my $parrent             = $selfparam->{'parrent'};
        my $whoami              = $selfparam->{'whoami'};
        my $colFeats            = $selfparam->{'col_feat'};
        my $gen_csources_target = $selfparam->{'source_path'};
        my $gen_headers_target  = $selfparam->{'header_path'};
        my %selfparam           = %$selfparam;
        my @filesToGenerate     = @$filearray;
        my $ShortCut            = $selfparam->{'ShortCut'};

        my $containername = "DELib_" . $element->{Name} . "_" . $ShortCut;

        foreach my $file (@filesToGenerate) {
##### add to cfiles
            my $filecontent      = delib_glbscripts_support::readFile($file);
            my $self_store_dir_2 = $self_store_dir;
            $self_store_dir_2 =~ s/\\/\\\\/g;
            $file =~ s/$self_store_dir_2//;
###replace tempalte content
            $filecontent = delib_glbscripts_support::replaceInTPL( $filecontent, $element );
            if ( !defined $element->{TWINFLOW_FEAT} ) {
                $element->{TWINFLOW_FEAT} = 0;
            }
            if (   ( $element->{TWINFLOW_FEAT} eq 0 )
                or ( lc $whoami eq lc $parrent ) )
            {
                $filecontent = delib_glbscripts_support::replaceBXXXWith( $filecontent, '' );
                $filecontent =~ s/<INSERTDEFINES>/$defines/g;
                if ( $parrent =~ /stdsens/ ) {
                    $file =~ s/$parrent/$element->{name}_stdsens/;
                }
                else {
                    $file =~ s/$parrent/$element->{name}/;
                }
                if ( $file =~ /ct$/ ) {
                    $file =~ s/\.ct/_auto\.c/;
                    conf_process::RegisterDynamicArtifact( 'GEN_CSOURCES_TARGET', $file, 'CSRC', $containername, 'FC', lc $whoami . "_process" );
                    $file = $gen_csources_target . $file;
                    conf_process::Log("write: $file \n");
                    delib_glbscripts_support::writeFile( $file, $filecontent );
                }
                if ( $file =~ /ht$/ ) {
                    $file =~ s/\.ht/_auto\.h/;
                    conf_process::RegisterDynamicArtifact( 'GEN_HEADERS_TARGET', $file, 'HDR', $containername, 'FC', lc $whoami . "_process" );
                    $file = $gen_headers_target . $file;
                    conf_process::Log("write: $file \n");
                    delib_glbscripts_support::writeFile( $file, $filecontent );
                }
            }
            elsif ( $element->{TWINFLOW_FEAT} eq 1 ) {
                my $sourceFile = $filecontent;
                $filecontent = delib_glbscripts_support::replaceBXXXWith( $filecontent, 'B1' );
                if ( $parrent =~ /stdsens/ ) {
                    $file =~ s/$parrent/$element->{name}_stdsens/;
                }
                else {
                    $file =~ s/$parrent/$element->{name}/;
                }
                $file =~ s/$parrent/$element->{name}/;
                my $secondrun = $file;
                if ( $file =~ /ct$/ ) {
                    $file =~ s/\.ct/B1_auto\.c/;
                    conf_process::RegisterDynamicArtifact( 'GEN_CSOURCES_TARGET', $file, 'CSRC', $containername, 'FC', lc $whoami . "_process" );
                    $file = $gen_csources_target . $file;
                    conf_process::Log("write: $file \n");
                    delib_glbscripts_support::writeFile( $file, $filecontent );
                }
                if ( $file =~ /ht$/ ) {
                    $file =~ s/\.ht/B1_auto\.h/;
                    conf_process::RegisterDynamicArtifact( 'GEN_HEADERS_TARGET', $file, 'HDR', $containername, 'FC', lc $whoami . "_process" );
                    $file = $gen_headers_target . $file;
                    conf_process::Log("write: $file \n");
                    delib_glbscripts_support::writeFile( $file, $filecontent );
                }
                $filecontent = $sourceFile;
                $filecontent = delib_glbscripts_support::replaceBXXXWith( $filecontent, 'B2' );
                $file        = $secondrun;
                if ( $file =~ /ct$/ ) {
                    $file =~ s/\.ct/B2_auto\.c/;
                    conf_process::RegisterDynamicArtifact( 'GEN_CSOURCES_TARGET', $file, 'CSRC', $containername, 'FC', lc $whoami . "_process" );
                    $file = $gen_csources_target . $file;
                    conf_process::Log("write: $file \n");
                    delib_glbscripts_support::writeFile( $file, $filecontent );
                }
                if ( $file =~ /ht$/ ) {
                    $file =~ s/\.ht/B2_auto\.h/;
                    conf_process::RegisterDynamicArtifact( 'GEN_HEADERS_TARGET', $file, 'HDR', $containername, 'FC', lc $whoami . "_process" );
                    $file = $gen_headers_target . $file;
                    conf_process::Log("write: $file \n");
                    delib_glbscripts_support::writeFile( $file, $filecontent );
                }
            }
        }
    }

    sub generateSourceAndHeader {

        my $selfparam = shift;

        my $self_store_dir        = $selfparam->{'self_store_dir'};
        my $shortcut              = $selfparam->{'shortcut'};
        my $element               = $selfparam->{'element'};
        my $collectiveFeaturesRef = $selfparam->{'col_feat'};
        my $col_defines           = $selfparam->{'col_defines'};
        my @filesToGenerate       = ();

        my $defines = delib_glbscripts_support::prepareDefines( $element, $collectiveFeaturesRef );
        ### add col defines
        $defines .= $$col_defines;

        delib_glbscripts_support::fillCTHT( $self_store_dir, \@filesToGenerate, $shortcut );
        delib_glbscripts_support::genCHFile( \@filesToGenerate, $defines, $selfparam );
    }

    sub writeMainHeader {
        my $selfparam          = shift;
        my $self_store_dir     = $selfparam->{'self_store_dir'};
        my $parrent            = $selfparam->{'parrent'};
        my $whoami             = $selfparam->{'whoami'};
        my $colFeats           = $selfparam->{'col_feat'};
        my $col_defines        = $selfparam->{'col_defines'};
        my $gen_headers_target = $selfparam->{'targets'}->{'gen_headers_target'};
        my $gen_pavala_target = $selfparam->{'targets'}->{'gen_pavala_target'};
#        if ( $gen_headers_target ne "" && $gen_pavala_target eq "" ) { @todo why was gen_pavala_target here ?
        if ( $gen_headers_target ne "" ) {
            my $file        = lc $whoami . "_auto.h";
            my $filecontent = "#ifndef " . uc $parrent . "_H                                        /* protect multiple includes */ \n";
            $filecontent .= "#define " . uc $parrent . "_H\n\n\n";

            foreach my $feature ( sort( keys %$colFeats ) ) {
                if (   $feature eq "COL_NAME_FEAT"
                    || $feature eq "COL_TWINFLOW_FEAT" )
                {
                    #impment xor
                }
                else {
                    $filecontent .= "#define $feature $$colFeats{$feature}\n";
                }
            }
            $filecontent .= $$col_defines;
            $filecontent .= "\n";
            $filecontent .= "
#define DELIB_TWINFLOW 1
#define DELIB_TWINFLOWB1 1
#define DELIB_TWINFLOWB2 2
";
            $filecontent .= "#endif\n";
            conf_process::RegisterDynamicArtifact( 'GEN_HEADERS_TARGET', $file, 'HDR', $whoami, 'FC', lc $whoami . "_process" );
            $file = $gen_headers_target . $file;
            delib_glbscripts_support::writeFile( $file, $filecontent );
        }
    }

    sub genDocu {
        my $selfparam          = shift;
        my $self_store_dir     = $selfparam->{'self_store_dir'};
        my $element            = $selfparam->{'element'};
        my $parrent            = $selfparam->{'parrent'};
        my $whoami             = $selfparam->{'whoami'};
        my $colFeats           = $selfparam->{'col_feat'};
        my $col_defines        = $selfparam->{'col_defines'};
        my $gen_headers_target = $selfparam->{'header_path'};
        my $gen_fs_target      = $selfparam->{'fs_path'};
        my $gen_eps_target     = $selfparam->{'eps_path'};
        my $gen_xdidoc_target  = $selfparam->{'xdidoc_path'};
        my $gen_axl_target     = $selfparam->{'axl_path'};
        my $shortcut           = $selfparam->{'shortcut'};
        my $ShortCut           = $selfparam->{'ShortCut'};
        my $root               = "./";

        my $WhoAmI = "DELib_" . $ShortCut;

        my $docufiles;
        my $hashNode = conf_process::Pop( uc $whoami );
        my $hashref;
        my $string;
        foreach my $tempRef ( @{$hashNode} ) {
            if ( exists $tempRef->{'DOCUFILES'} ) {
                $string = $tempRef->{'DOCUFILES'};
            }
        }
        undef $hashNode;
        eval $string;
        my $WHOAMI = uc($whoami);

        # get path to docufile and only do the docu stuff, if it exists
        my $docupath         = $hashref->{$WHOAMI}->{'doc'}[0];
        my @docufileslist    = ();
        my $epsfiles         = $hashref->{$WHOAMI}->{'pic'};
        my @epsfileslist     = ();
        my $axlfiles         = $hashref->{$WHOAMI}->{'picsrc'};
        my @axlfileslist     = ();
        my @xdidatafileslist = ();
        my $xdifile          = ();
        my $xdidocfile       = ();

        if ( !$docupath ) {

            my $filefilter = $whoami . "_";

            if ( defined(&conf_process::GetArtefacts) ) {
                my @Files = conf_process::GetArtefacts();
                foreach my $file (@Files) {
                    if ( $file =~ /$filefilter/ ) {

                        if ( $file =~ /fs\.xml/ ) {
                            $docupath = $file;
                        }
                        elsif ( $file =~ /xdidoc/ ) {
                            $xdidocfile = $file;
                        }
                        elsif ( $file =~ /xdi\.xml/ ) {
                            $xdifile = $file;
                        }
                        elsif ( $file =~ /eps/ ) {
                            push @epsfileslist, $file;
                        }
                        elsif ( $file =~ /axl/ ) {
                            push @axlfileslist, $file;
                        }
                    }
                }
            }
        }
        if ($docupath) {
            $docupath = "delib" if $docupath eq "";
            if ( -e $docupath ) {

                # parent container name for dyn. artifacts
                my $containername = "DELib_" . $element->{Name} . "_" . $ShortCut;
                print "\nDocu processing for $element->{Name} using $whoami\n";

                if ( $gen_fs_target eq "" ) {
                    print "FS target not found, skipping docu file generation\n";
                }
                else {
                    if ( $docupath ne "delib" ) {

                        my $docufile = delib_glbscripts_support::processFile( $docupath, $selfparam, "noRefClean" );

                        # Set the new shortname aka unique name
                        $docufile =~ s/(<SHORT-NAME>)$WhoAmI(<\/SHORT-NAME>)/$1DELib_$element->{Name}_$ShortCut$2/g;

                        # modify cross references local instead of lib docu
                        $docufile =~ s/(<XREF[ a-zA-Z0-9_\-="]*>DELib_)$shortcut(\/\w*<\/XREF>)/$1$element->{Name}$2/g;

                        # modify all shortnames which are associated to eps files
                        my $whoamilc  = lc($whoami) . "_";
                        my $shortname = $whoamilc . lc( $element->{Name} ) . "_auto_";
                        $docufile =~ s/(<SHORT-NAME>)$whoamilc([a-z0-9_]*<\/SHORT-NAME>)/$1$shortname$2/g;

                        # store dyn. file
                        my $docfilename = $whoamilc . $element->{name} . "_auto_fs.xml";
                        print "Dyn docu file: " . $gen_fs_target . $docfilename . "\n";

                        #open( DOCOUT, ">$gen_fs_target$docfilename" );
                        #binmode( DOCOUT, ':encoding(iso-8859-1)' );
                        #print DOCOUT $docufile;
                        #close(DOCOUT);
                        delib_glbscripts_support::writeFile( $gen_fs_target . $docfilename, $docufile, "iso-8859-1" );

                        # register file
                        conf_process::RegisterDynamicArtifact( 'GEN_TDOC_TARGET', $docfilename, 'TDOC', $containername, 'SPEC', lc $whoami . "_process" );

                        ###### FIND BIT POSTITIONS
#
#                        getPverRoot($gen_fs_target);
#                        my %BitpositionsFromPavast;
#                        my %BitpositionsFromFs;
#                        my $temp;
#                        my %hash;
#                        my $xml_tag;
#                        my $xml_value;
#                        my $errorcount;
#                        $errorcount     = 0;
#                        $pavastfileName = $parrent . "_pavast.xml";
#
#                        use File::Find;
#                        find( { wanted => \&find_pavast, no_chdir => 1 }, $pver_root . "/DELib/" );
#
#                        my $fileContent = readFile($pavastfileName);
#
#                        my @lines = split( "\n", $fileContent );
#
#                        my $syscondFound = 0;
#                        my @sysconds     = ();
#
#                        foreach my $temp (@lines) {
#                            chomp($temp);
#
#                            #print "temp: $temp\n";
#                            if ( $temp =~ m/<SW-SYSTEMCONSTS>/ ) {
#                                $syscondFound = 1;
#                            }
#                            elsif ( $temp =~ m/<\/SW-SYSTEMCONSTS>/ ) {
#                                $syscondFound = 0;
#                                last;
#                            }
#
#                            if ( $syscondFound eq 1 ) {
#                                push @sysconds, $temp;
#                            }
#                        }
#
#                        my $longname = "";
#
#                        foreach my $temp (@sysconds) {
#                            if (   $temp =~ m/<SW-SYSTEMCONST>/
#                                or $temp =~ m/<SW-SYSTEMCONST ID=\".*?\">/ )
#                            {
#                                $syscondFound = 1;
#                            }
#                            if (    $temp =~ m/<LONG-NAME>/
#                                and $syscondFound eq 1 )
#                            {
#                                $temp =~ m/<(.*?)>(.*?)<\/(.*?)>/;
#                                $longname = $2;
#                            }
#                            if (    ( $temp =~ m/<SHORT-NAME>/ and $syscondFound eq 1 )
#                                and ( $temp =~ m/STMON/ ) )
#                            {
#
#                                #get Shortname
#                                $temp =~ m/<(.*?)>(.*?)<\/(.*?)>/;
#                                $shortname = $2;
#                                $BitpositionsFromPavast{$shortname} = $longname;
#
#                            }
#                            elsif ( $temp =~ m/<\/SW-SYSTEMCONST>/ ) {
#                                $syscondFound = 0
#
#                            }
#                        }
#                        $fileContent = readFile($docupath);
#
#                        @lines = split( "\n", $fileContent );
#
#                        my $docu_sy_en_longname;
#                        my $docu_sy_de_longname;
#                        my $tablefound = 0;
#                        my $BPName     = 0;
#                        my $BPstatus;
#                        my @tables;
#
#                        foreach my $temp (@lines) {
#                            chomp($temp);
#
#                            if ( $temp =~ m/<TABLE>/ ) {
#                                $tablefound = 1;
#                            }
#                            elsif ( $temp =~ m/<\/TABLE>/ ) {
#                                $tablefound = 0;
#                            }
#
#                            if ( $tablefound eq 1 ) {
#                                push @tables, $temp;
#                            }
#                        }
#                        foreach my $temp (@tables) {
#                            chomp($temp);
#
#                            if ( $temp =~ m/<(.*?)>DELIB_(.*?)_BP<\/(.*?)>/ ) {
#                                $temp =~ m/<(.*?)>(.*?)<\/(.*?)>/;
#                                $BPName   = $2;
#                                $BPstatus = 1;
#
#                            }
#                            elsif ( $temp =~ m/L="de"/ ) {
#                                $temp =~ m/<(.*?)>(.*?)<\/(.*?)>/;
#                                $docu_sy_de_longname = $2;
#
#                            }
#                            elsif ( $temp =~ m/L="en"/ ) {
#                                $temp =~ m/<(.*?)>(.*?)<\/(.*?)>/;
#                                $docu_sy_en_longname = $2;
#
#                                $longname = 'e_:' . $docu_sy_en_longname . ':_e;d_:' . $docu_sy_de_longname . ':_d';
#                                if ( $BPstatus == 1 ) {
#                                    $BitpositionsFromFs{$BPName} = $longname;
#                                }
#                                $BPstatus = 0;
#                            }
#                        }
#
#                        while ( ( $shortname, $longname ) = each %BitpositionsFromPavast ) {
#                            if ( exists $BitpositionsFromFs{$shortname} ) {
#                                print $shortname . " found in FS\n";
#                                my $bpPavast = encode( 'iso-8859-1', $BitpositionsFromPavast{$shortname} );
#                                my $bpFsFile = encode( 'iso-8859-1', $BitpositionsFromFs{$shortname} );
#                                $bpPavast =~ s/(ae|ue|oe|ss|ö|ü|ä|ß)//ig;
#                                $bpFsFile =~ s/(ae|ue|oe|ss|ö|ü|ä|ß)//ig;
#                                if ( $bpPavast eq $bpFsFile ) {
#                                    print "longnames match\n";
#                                }
#                                else {
#                                    conf_process::Log("longnames dont match for $shortname \nPavast $BitpositionsFromPavast{$shortname}\nFS $BitpositionsFromFs{$shortname}\n");
#                                    print( encode( 'cp850', "longnames dont match for $shortname \nPavast $BitpositionsFromPavast{$shortname}\nFS $BitpositionsFromFs{$shortname}\n" ) );
#                                    $errorcount++;
#                                }
#                            }
#                            else {
#                                conf_process::Log("$shortname does not exist in FS\n");
#                                print("$shortname does not exist in FS\n");
#                                $errorcount++;
#                            }
#                        }
#
#                        while ( ( $shortname, $longname ) = each %BitpositionsFromFs ) {
#                            if (   $shortname =~ m/DELIB_ELECACTR_STMON/
#                                || $shortname =~ m/DELIB_STDACTR_STMON/
#                                || $shortname =~ m/DELIB_STDSENS_STMON/
#                                || $shortname =~ m/DELIB_ACTRSTEP_STMON/ )
#                            {
#                                if ( exists $BitpositionsFromPavast{$shortname} ) {
#                                    print $shortname . " found in Pavast\n";
#                                    my $bpPavast = encode( 'iso-8859-1', $BitpositionsFromPavast{$shortname} );
#                                    my $bpFsFile = encode( 'iso-8859-1', $BitpositionsFromFs{$shortname} );
#                                    $bpPavast =~ s/(ae|ue|oe|ss|ö|ü|ä|ß)//ig;
#                                    $bpFsFile =~ s/(ae|ue|oe|ss|ö|ü|ä|ß)//ig;
#                                    if ( $bpPavast eq $bpFsFile ) {
#                                        print "longnames match\n";
#                                    }
#                                    else {
#                                        conf_process::Log("longnames dont match for $shortname \nPavast $BitpositionsFromPavast{$shortname}\nFS $BitpositionsFromFs{$shortname}\n");
#                                        print( encode( 'cp850', "longnames dont match for $shortname \nPavast $BitpositionsFromPavast{$shortname}\nFS $BitpositionsFromFs{$shortname}\n" ) );
#                                        $errorcount++;
#                                    }
#                                }
#                                else {
#                                    conf_process::Log("$shortname does not exist in Pavast\n");
#                                    print("$shortname does not exist in Pavast\n");
#                                    $errorcount++;
#                                }
#                            }
#                        }
#                        if ( $errorcount eq 0 ) {
#                            print "no mismatches in stmon bit informations";
#                        }
#                        else {
#                            #conf_process::Exit("There is mismatch of stMon bit information between the pavast and FS file. Please correct the errors and run again" );
#                            print("There is mismatch of stMon bit information between the pavast and FS file. Please correct the errors and run again");
#                        }
                        #### FIND BIT END
                    }
                }

                if ( $gen_eps_target eq "" ) {
                    print "EPS target not found, skipping picture generation\n";
                    ##conf_process::Exit("target for eps empty!");
                }
                else {

                    # get all eps files from list
                    if ( @epsfileslist or defined $epsfiles ) {
                        my $count = 0;

                        @epsfileslist = @$epsfiles if !@epsfileslist;

                        # iterate through all files
                        foreach my $epsfile (@epsfileslist) {
                            $count++;
                            my $pic = readFile($epsfile);

                            # only replace wildcards, but not features
                            $pic = delib_glbscripts_support::replaceInDocu( $pic, $element );

                            # build filename, store file and register
                            my $dynepsfile = $epsfile;
                            $dynepsfile =~ s/.*(\/|\\)//;
                            my $repl = $shortcut . "_" . $element->{name};
                            $dynepsfile =~ s/$shortcut/$repl\_auto/;

                            delib_glbscripts_support::writeFile( $gen_eps_target . $dynepsfile, $pic );
                            conf_process::RegisterDynamicArtifact( 'GEN_EPS_TARGET', $dynepsfile, 'PIC', $containername, 'SPEC', lc $whoami . "_process" );
                        }
                        print "Number of dyn EPS generated: $count\n";
                    }

                }

                if ( $gen_xdidoc_target eq "" ) {
                    print "XDIDOC target not found, skipping xdi docu generation\n";

                    #conf_process::Exit("xdidoc target empty!!!");
                }
                else {
                    conf_process::Log("gen xdi doc $gen_xdidoc_target\n");

                    print "start xdidoc\n";

                    # get xdidoc file, and process it, if existent
                    my $xdidocfile = $self_store_dir . lc $whoami . "_xdidoc.xt";
                    print "xdifile : $xdidocfile\n";
                    if ( -e $xdidocfile ) {
                        my $xdidocout = delib_glbscripts_support::processFile( $xdidocfile, $selfparam );
                        $xdidocout =~ s/$WhoAmI/DELib_$element->{Name}_$ShortCut/;
                        $xdidocout =~ s/BXXX//g;
                        my $xdidocfilename = lc $whoami . "_" . $element->{name} . "_auto_xdidoc.xml";
                        print "Dyn xdidoc file: " . $gen_xdidoc_target . $xdidocfilename . "\n";
                        delib_glbscripts_support::writeFile( $gen_xdidoc_target . $xdidocfilename, $xdidocout );
                        conf_process::RegisterDynamicArtifact( 'GEN_XDIDOC_TARGET', $xdidocfilename, 'XDIDOC', $containername, 'SPEC', lc $whoami . "_process" );
                    }

                    print "start xdidata\n";

                    # get xdidata file, and process it, if existent
                    $xdifile = $self_store_dir . lc $whoami . "_xdidata.xt";
                    print "xdidatafile : $xdifile\n";
                    if ( -e $xdifile ) {
                        my $xdiout = delib_glbscripts_support::processFile( $xdifile, $selfparam );
                        $xdiout =~ s/$WhoAmI/DELib_$element->{Name}_$ShortCut/;
                        $xdiout =~ s/BXXX//g;
                        my $xdifilename = lc $whoami . "_" . $element->{name} . "_auto_xdi.xml";
                        print "Dyn xdidata file: " . $gen_xdidoc_target . $xdifilename . "\n";
                        delib_glbscripts_support::writeFile( $gen_xdidoc_target . $xdifilename, $xdiout );
                        conf_process::RegisterDynamicArtifact( 'GEN_XDIXML_TARGET', $xdifilename, 'XDIXML', $containername, 'SPEC', lc $whoami . "_process" );
                    }
                }

                if ( $gen_axl_target eq "" ) {
                    print "AXL target not found, skipping axl generation\n";
                }
                else {
                    # get all axl files from list
                    if ( @axlfileslist or defined $axlfiles ) {

                        @axlfileslist = @$axlfiles if !@axlfileslist;

                        foreach my $axlfile (@axlfileslist) {
                            my $ziphandle = Archive::Zip->new($axlfile);
                            my @members   = $ziphandle->members();
                            foreach my $member (@members) {

                                #edit contents
                                my $contents = $member->contents();

                                $contents = delib_glbscripts_support::replaceInDocu( $contents, $element );
                                $member->contents($contents);
                            }
                            my $dynaxlfile = $axlfile;
                            $dynaxlfile =~ s/.*(\/|\\)//;
                            my $newfilename = $shortcut . "_" . $element->{name} . "_auto";
                            $dynaxlfile =~ s/$shortcut/$newfilename/;
                            $ziphandle->writeToFileNamed("$gen_axl_target$dynaxlfile");
                            print "Dyn axl file: " . $gen_axl_target . $dynaxlfile . "\n";
                            conf_process::RegisterDynamicArtifact( 'GEN_AXL_TARGET', $dynaxlfile, 'AXL', $containername, 'SPEC', lc $whoami . "_process" );
                        }
                    }
                }

            }
        }
    }

    sub checkGraylist {
        my $href                  = shift;
        my $whoami                = shift;
        my $ref                   = shift;
        my %graylist              = %$ref;
        my $name                  = uc $whoami . "_NAME";
        my $_name                 = $href->{$name}->{'content'};
        my $modulevalue           = "";
        my $abbrevphys            = "";
        my $compu_method_phys     = "";
        my $compu_method_gradphys = "";
        my $compu_method_rmpphys  = "";
        my $compu_method_diffphys = "";
        my %rthash                = ();

        if ( $whoami eq 'DELIB_STDSENS' ) {
            if ( exists $graylist{$_name} ) {
                my @compulist = split( /,/, $graylist{$_name} );
                $modulevalue                   = $compulist[0];
                $rthash{modulevalue}           = delib_glbscripts_support::lineCleaner($modulevalue);
                $abbrevphys                    = $compulist[1];
                $rthash{abbrevphys}            = delib_glbscripts_support::lineCleaner($abbrevphys);
                $compu_method_phys             = $compulist[2];
                $rthash{compu_method_phys}     = delib_glbscripts_support::lineCleaner($compu_method_phys);
                $compu_method_gradphys         = $compulist[3];
                $rthash{compu_method_gradphys} = delib_glbscripts_support::lineCleaner($compu_method_gradphys);
                $compu_method_rmpphys          = $compulist[4];
                $rthash{compu_method_rmpphys}  = delib_glbscripts_support::lineCleaner($compu_method_rmpphys);
                $compu_method_diffphys         = $compulist[5];
                $rthash{compu_method_diffphys} = delib_glbscripts_support::lineCleaner($compu_method_diffphys);

            }
            elsif ( $_name =~ /TestSens/ ) {
                print "WARNING:  ELEMENT $_name NOT CLEARED FOR USE IN THIS VERSION OF DELIB!\n";
                conf_process::Log("WARNING:  ELEMENT $_name NOT CLEARED FOR USE IN THIS VERSION OF DELIB!\n");
            }
            else {
                print("ELEMENT $_name NOT CLEARED FOR USE IN THIS VERSION OF DELIB!\n");

                #conf_process::Exit( "ELEMENT $_name NOT CLEARED FOR USE IN THIS VERSION OF DELIB!\n" );
            }

        }
        else {
            if ( exists $graylist{$_name} ) {

                #print "hurray $whoami $_name found\n";
            }
            else {
                conf_process::Log("WARNING:  ELEMENT $_name NOT CLEARED FOR USE IN THIS VERSION OF DELIB!\n");
                print("WARNING:  ELEMENT $_name NOT CLEARED FOR USE IN THIS VERSION OF DELIB!\n");

                #print "check $whoami config.rt for $_name\n";
            }
        }

        conf_process::Log( Dumper($href) );
        return \%rthash;
    }

    sub createFolder {
        my $path  = shift;    #path to the folder
        my $fname = shift;    #foldername

        #create folder
        unless ( -e ( $path . $fname ) or mkdir( $path . $fname ) ) {
            conf_process::Log("Folder couldn't be created (maybe write protected or already exists)");
        }
    }

    sub registerPushIntentions {
        my $WHOAMI = shift;

        foreach my $pushIntention (qw( EEP DSM AVS ATS DIO PWMOUT PWMIN BYP ETC OS ENGDA DSM_XDI HBR DIAXDI)) {
            conf_process::PushIntention( $WHOAMI, $pushIntention )
              if conf_process::IsModuleExistent($pushIntention) eq 1;
        }

    }

    sub getConfiguration {
        my $selfparam = shift;

        my $self_store_dir        = $selfparam->{'self_store_dir'};
        my $parrent               = $selfparam->{'parrent'};
        my $shortcut              = $selfparam->{'shortcut'};
        my $whoami                = $selfparam->{'whoami'};
        my $graylistfile          = $selfparam->{'graylistfile'};
        my $dtd                   = $selfparam->{'dtd'};
        my $configuredDevicesRef  = ();
        my $collectiveFeaturesRef = $selfparam->{'col_feat'};
        my $col_definesRef        = $selfparam->{'col_defines'};

        ################################################################################################
        # get the available Features from DTD-file
        ################################################################################################
        my $featListRef = delib_glbscripts_support::getAvailableFeatures( $whoami, $self_store_dir, $dtd );
        my @featureList = @{$featListRef};

        my $hashNode = conf_process::Pop( uc $parrent );

        my $importSyscond = uc $parrent . "_IMPORTED_SYSCOND";
        my $devices       = uc $parrent . "_DEVICES";
        my $device        = uc $parrent . "_DE";

        my $impSysRef = "";
        my $devRef;
        my %externalSysconds = ();

        foreach my $hashRef (@$hashNode) {
            my %hash = %$hashRef;
            foreach my $key ( keys(%hash) ) {
                if ( $key eq $importSyscond ) {
                    $impSysRef = $hash{$key}->[0];
                }
                elsif ( $key eq $devices ) {
                    $devRef = $hash{$key}->[0]->{$device};
                }
            }
        }

        if ( $impSysRef ne "" ) {
            my %hash = %$impSysRef;
            foreach my $elem ( keys %hash ) {
                if (   $elem ne "content"
                    && $elem ne "Module"
                    && $elem ne "FileRef" )
                {
                    my $key   = $elem;
                    my $regex = uc $parrent . "_IMPORTED_";
                    $key =~ s/$regex//;
                    $externalSysconds{$key} = $hash{$elem}->{content};
                }
            }
        }

        ################################## GRAYLIST ################################
        my $filecontent  = delib_glbscripts_support::readFile($graylistfile);
        my $graylist_ref = delib_glbscripts_support::getGrayList($filecontent);
        my %graylist     = %$graylist_ref;

        foreach my $href (@$devRef) {
            my $rtref = delib_glbscripts_support::checkGraylist( $href, uc $parrent, \%graylist );
            push @$configuredDevicesRef, delib_glbscripts_support::newElement( $href, \@featureList, uc $parrent, \%externalSysconds, $rtref );
        }

        ##################### COL DEFINES ####################################
        foreach my $feature (@featureList) {
            my $collectiveFerature = "COL_" . $feature;
            $collectiveFeaturesRef->{$collectiveFerature} = 0;
        }
        foreach my $element (@$configuredDevicesRef) {
            conf_process::Log("prepare collective systemconstants for $element->{name}\n");
            foreach my $collective ( keys %$collectiveFeaturesRef ) {
                my $feature = $collective;
                $feature =~ s/COL_//;
                $collectiveFeaturesRef->{$collective} = 1
                  if ( $element->{$feature} >= 1 );
            }
        }
        $$col_definesRef = "\n#define COL_" . uc $shortcut . "_FEAT " . ( @$configuredDevicesRef ? 1 : 0 ) . "\n";
        return $configuredDevicesRef;
    }

    sub fillTargetPaths {
        my $target_path_arr = shift;
        my $targetPathsRef  = shift;

        $targetPathsRef->{'gen_csources_target'} = $$target_path_arr[0];
        $targetPathsRef->{'gen_headers_target'}  = $$target_path_arr[1];
        $targetPathsRef->{'gen_pavast_target'}   = $$target_path_arr[4];
        $targetPathsRef->{'gen_report_target'}   = $$target_path_arr[6];
        $targetPathsRef->{'gen_pavala_target'}   = $$target_path_arr[15];
        $targetPathsRef->{'gen_eps_target'}      = $$target_path_arr[19];
        $targetPathsRef->{'gen_fs_target'}       = $$target_path_arr[22];
        $targetPathsRef->{'gen_xdidoc_target'}   = $$target_path_arr[22];
        $targetPathsRef->{'gen_axl_target'}      = $$target_path_arr[24];
        ##todo IMPORTANT  add acromp and tdoc target

    }

    sub DelibForward {
        my $selfparam   = shift;
        my $targetPaths = shift;
        my $globals     = shift;

        my $self_store_dir = $selfparam->{'self_store_dir'};

        my $gen_fs_target      = $targetPaths->{'gen_fs_target'};
        my $gen_xdidoc_target  = $targetPaths->{'gen_xdidoc_target'};
        my $gen_pavala_target  = $targetPaths->{'gen_pavala_target'};
        my $gen_headers_target = $targetPaths->{'gen_headers_target'};
        $selfparam->{'debug'} = $globals->{'debug'};
        my $ecucvalues_file = $selfparam->{'whoami'} . "_prot_ecucvalues.arxmlt";

        ##################### DYN DOKU ########################################
        if ( $gen_fs_target ne "" && $gen_xdidoc_target ne "" ) {
            delib_glbscripts_support::genDocu($selfparam);
        }

        ########################### CONFDATA ###########################
        my $file = $globals->{'baseconfdata'};
        if ( -e $file ) {
            delib_glbscripts_support::pushConfiguration( $file, $selfparam, 'conf' );
        }
        ########################### XDIDATA #############################
        $file = $globals->{'xdidata'};
        if ( -e $file ) {
            delib_glbscripts_support::pushConfiguration( $file, $selfparam, 'xdi' );
        }
        ########################### ECUCVALUES #############################
        $file = $self_store_dir. $ecucvalues_file;
        if ( -e $file ) {
            delib_glbscripts_support::pushECUC( $file, $selfparam );
        }
        ### update Longnames for DSM_report
        delib_glbscripts_support::UpdateLongnamesForDSM($selfparam);

        ######################### PAVAST ############################
        $file = $globals->{'metapavast'};
        if ( -e $file and $targetPaths->{'gen_pavast_target'} ne "" ) {
            delib_glbscripts_support::genPavast( $file, $selfparam );
        }
        ####################### PAVALA ##############################
        $file = $globals->{'baseconfdata'};
        if ( -e $file ) {
            if ( $gen_pavala_target ne '' ) {
                delib_glbscripts_support::writeAndRegisterPavala( $file, $selfparam, );
            }
        }
        ########################## C & H FILES ################################
        if ( $gen_headers_target ne "" ) {
            delib_glbscripts_support::generateSourceAndHeader($selfparam);
        }
    }

    sub fillForConfig {

        #delib_glbscripts_support::fillForConfig(\%selfparam, $self_store_dir,
        #	\%globals, \%targetPaths, \$col_defines, \%df, \%collectiveFeatures  );

        my $selfparam          = shift;
        my $self_store_dir     = shift;
        my $globals            = shift;
        my $targetPaths        = shift;
        my $col_defines        = shift;
        my $df                 = shift;
        my $collectiveFeatures = shift;

        $selfparam->{'self_store_dir'} = $self_store_dir;
        $selfparam->{'parrent'}        = $globals->{'parrent'};
        $selfparam->{'shortcut'}       = lc $globals->{'ShortCut'};
        $selfparam->{'whoami'}         = lc $globals->{'whoami'};
        $selfparam->{'graylistfile'}   = $globals->{'graylistfile'};
        $selfparam->{'dtd'}            = $globals->{'dtd'};
        $selfparam->{'col_feat'}       = $collectiveFeatures;
        $selfparam->{'dfRef'}          = $df;
        $selfparam->{'col_defines'}    = $col_defines;
        $selfparam->{'targets'}        = $targetPaths;
    }

    sub fillForForward {

        #(\%selfparam, $element, $self_store_dir, \%globals, \%targetPaths ,\$col_defines, \%df, \%collectiveFeatures );

        my $selfparam          = shift;
        my $element            = shift;
        my $self_store_dir     = shift;
        my $globals            = shift;
        my $targetPaths        = shift;
        my $col_defines        = shift;
        my $df                 = shift;
        my $collectiveFeatures = shift;

        $selfparam->{'element'}           = $element;
        $selfparam->{'self_store_dir'}    = $self_store_dir;
        $selfparam->{'whoami'}            = lc $globals->{'whoami'};
        $selfparam->{'parrent'}           = lc $globals->{'parrent'};
        $selfparam->{'shortcut'}          = lc $globals->{'ShortCut'};
        $selfparam->{'ShortCut'}          = $globals->{'ShortCut'};
        $selfparam->{'col_feat'}          = $collectiveFeatures;
        $selfparam->{'col_defines'}       = $col_defines;
        $selfparam->{'dfRef'}             = $df;
        $selfparam->{'source_path'}       = $targetPaths->{'gen_csources_target'};
        $selfparam->{'header_path'}       = $targetPaths->{'gen_headers_target'};
        $selfparam->{'gen_pavast_target'} = $targetPaths->{'gen_pavast_target'};
        $selfparam->{'gen_pavala_target'} = $targetPaths->{'gen_pavala_target'};
        $selfparam->{'fs_path'}           = $targetPaths->{'gen_fs_target'};
        $selfparam->{'eps_path'}          = $targetPaths->{'gen_eps_target'};
        $selfparam->{'xdidoc_path'}       = $targetPaths->{'gen_xdidoc_target'};
        $selfparam->{'axl_path'}          = $targetPaths->{'gen_axl_target'};
    }

    sub ECUParser_handle_start {

        my ( $expat, $element, %attrs ) = @_;

        #check for attributes and add them to the element string
        #if (%attrs) {
        #	while ( my ( $key, $value ) = each(%attrs) ) {
        #		if ( $key ne 'ID' ) {
        #			$element .= " $key=\"$value\"";
        #		}
        #	}
        #}

        my $newElem = [$element];
        push @$currentRef, $newElem;
        push @refstack,    $currentRef;
        $currentRef = $newElem;

        #statemachine through xml file
        if ( $element eq "ELEMENTS" ) {

            #start of interesting block
            #print ("start elements\n");
            $parseECUState = "startElements";
        }
        elsif ( $parseECUState eq "startElements" and $element =~ /^ECUC-(\S+)-CONFIGURATION-VALUES$/ ) {

            #start of ECUC-* config values block
            #print ("start config values\n");
            $parseECUState = "startConfigValues";
        }
        elsif ( $parseECUState eq "startConfigValues" and $element eq "CONTAINERS" ) {

            #start of containers block
            #print ("start containers\n");
            $parseECUState = "startContainers";
        }
        elsif ( $parseECUState eq "startContainers" and $element eq "ECUC-CONTAINER-VALUE" ) {

            #start of container values block
            #print ("start container values\n");
            $parseECUState = "startContainerValues";
        }
        elsif ( $parseECUState eq "startContainerValues" and $element eq "SUB-CONTAINERS" ) {

            #start of sub container values block
            #print ("start sub-containers\n");
            $parseECUState = "startSubContainers";
        }
        elsif ( $parseECUState eq "startSubContainers" and $element eq "ECUC-CONTAINER-VALUE" ) {

            #start of container values block
            #print ("start sub-container values\n");
            $parseECUState = "startSubContainerValues";
        }
        elsif ( $parseECUState eq "startSubContainerValues" and $element eq "PARAMETER-VALUES" ) {

            #start of parameter values block
            #print ("start parameter values\n");
            $parseECUState = "startParameterValues";
        }
        elsif ( $parseECUState eq "startParameterValues" and $element eq "ECUC-NUMERICAL-PARAM-VALUE" ) {

            #start of the first parameter value
            #print ("start of the first parameter value\n");
            $parseECUState        = "startOneParameterValue";
            $parseECUValueStorage = "";
        }
        elsif ( $parseECUState eq "startOneParameterValue" and $element eq "ECUC-NUMERICAL-PARAM-VALUE" ) {

            #start of one other parameter value
            #print ("start of one other parameter value\n");
            $parseECUState        = "startOneParameterValue";
            $parseECUValueStorage = "";
        }

    }

    sub ECUParser_handle_end {
        my ( $expat, $element ) = @_;

        #print ("ECUParser_handle_end: $element\n");

        my $savedElement = pop @$currentRef;

        if ( $element eq 'SHORT-NAME' ) {

            if ( $parseECUState eq "startConfigValues" ) {

                #inside of module configuration values
                #short-name is something like 'rba_SyC'
                $parseECUTags{"rba_SyC__KEY"} = $savedElement->{'cont'};

                #print "found rba syc key: ".$parseECUTags{'rba_SyC__KEY'}."\n";
            }
            elsif ( $parseECUState eq "startContainerValues" ) {

                #inside of contatiner values block
                #short name is something like 'rba_SyC_CfgDataSet'
                $parseECUTags{"rba_SyC_Cfg__KEY"} = $savedElement->{'cont'};

                #print "found rba syc cgf key: ".$parseECUTags{'rba_SyC_Cfg__KEY'}."\n";
            }
            elsif ( $parseECUState eq "startSubContainerValues" ) {

                #inside of sub-contatiner values block
                #short name is something like '*_elecactrcoorr'
                $parseECUTags{"rba_SyC_User__KEY"} = $savedElement->{'cont'};

                #print "found rba syc user key: ".$parseECUTags{'rba_SyC_User__KEY'}."\n";
            }

        }
        elsif ( $element eq 'DEFINITION-REF' ) {
            if ( $parseECUState eq "startOneParameterValue" ) {

                #inside of parameter values block
                #we have found a definition of a variable

                my @stringArray = split( '/', $savedElement->{'cont'} );

                #check if we already got a valid value
                if ( $parseECUValueStorage eq "true" or $parseECUValueStorage eq "false" ) {

                    #value valid
                    $parseECUTags{ $stringArray[-1] . "__KEY" } = $parseECUValueStorage;

                    #clear storage
                    $parseECUValueStorage = "";
                }
                else {
                    $parseECUValueStorage = $stringArray[-1] . "__KEY";
                }

            }
        }
        elsif ( $element eq 'VALUE' ) {
            if ( $parseECUState eq "startOneParameterValue" ) {

                #inside of parameter values block
                #we have found a value

                if ( $savedElement->{'cont'} eq "true" or $savedElement->{'cont'} eq "false" ) {
                    if ( $parseECUValueStorage =~ /__KEY$/ ) {

                        #stored variablename looks valid
                        $parseECUTags{$parseECUValueStorage} = $savedElement->{'cont'};
                        $parseECUValueStorage = "";
                    }
                    else {
                        #no stored variable name present - store variable value
                        $parseECUValueStorage = $savedElement->{'cont'};
                    }
                }
                else {
                    # got an invalid value for a boolean variable
                    # abort build - how?
                }
            }
        }

        push @$currentRef, $savedElement;

        # from the references stack for the parrent array
        $currentRef = pop(@refstack);
    }

    sub ECUParser_handle_char {
        my ( $expat, $string ) = @_;
        if ( $string =~ /^\s*$/ ) {

            #ignore whitespaces
        }
        else {
            push @$currentRef, { 'cont' => $string };
        }
    }

    sub pushECUC {
        my $file      = shift;
        my $selfparam = shift;

        my $whoami = $selfparam->{'whoami'};
        my $Module = $whoami . "_process.pm";

        my $FileRef = $file;

        return "null" if ( $selfparam->{element}->{'ECU_GENR_SY'} ne 6 );

        my $fileContent = delib_glbscripts_support::readFile($file);
        $fileContent = delib_glbscripts_support::replace( $fileContent, $selfparam->{'element'}, $selfparam->{'col_feat'} );

        $rootRef    = [];
        $currentRef = $rootRef;

        my $ECUCparser = XML::Parser->new(
            Handlers => {
                Start => \&ECUParser_handle_start,
                End   => \&ECUParser_handle_end,
                Char  => \&ECUParser_handle_char
            }
        );
        $ECUCparser->parse($fileContent);

        printHash \%parseECUTags;

        my $data = {
            'rba_SyC__KEY'       => { 'content' => $parseECUTags{"rba_SyC__KEY"} },
            'rba_SyC_CfgDataSet' => {
                'rba_SyC_CfgDataSet__KEY' => { 'content' => $parseECUTags{"rba_SyC_Cfg__KEY"} },
                'rba_SyC_User'            => {
                    'FileRef'                 => $FileRef,
                    'Module'                  => $Module,
                    'rba_SyC_User_API_MEDC17' => { 'content' => $parseECUTags{"rba_SyC_User_API_MEDC17__KEY"} },
                    'rba_SyC_User_Port'       => { 'content' => $parseECUTags{"rba_SyC_User_Port__KEY"} },
                    'rba_SyC_User_Prolong'    => { 'content' => $parseECUTags{"rba_SyC_User_Prolong__KEY"} },
                    'rba_SyC_User_Shorten'    => { 'content' => $parseECUTags{"rba_SyC_User_Shorten__KEY"} },
                    'rba_SyC_User__KEY'       => { 'content' => $parseECUTags{"rba_SyC_User__KEY"} }
                }
            }
        };

        #print Dumper $data;
        conf_process::Push( uc $whoami, ["rba_SyC"], $data, '/RB/RBA/rba_SyC/EcucModuleDefs' );
    }

    sub find_pavast {
        if ( -f $_ ) {
            if ( $_ =~ /$pavastfileName/ ) {
                $pavastfileName = $_;
            }
        }
    }

    sub getPverRoot {
        $pver_root = shift;
        if ( index( $pver_root, "_gen" ) > 1 ) {
            $pver_root = substr( $pver_root, 0, index( $pver_root, '_gen' ) );
        }
        if ( index( $pver_root, "_bin" ) > 1 ) {
            $pver_root = substr( $pver_root, 0, index( $pver_root, '_bin' ) );
        }
        $pver_root = substr( $pver_root, 0, index( $pver_root, '_out' ) );
    }

    #end warnings
}

# anonymous function
{
    1;
}
