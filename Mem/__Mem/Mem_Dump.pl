#!/usr/bin/perl
# Mem_Dump.pl
# Version <siehe Variable $SCRIPT_VERSION!>
#
# Script zum Auswerten und interpretieren Dumps mit MemStack Daten
# Unterstuetzt werden Hex Dumps vom Fee, als auch Dumps für
# externes Eeprom.
# Offen: 
#   - Compress der Daten
#   - Auswertung History Daten
# ----------------------------------------------------------------

use Data::Dumper;
use Getopt::Long;
use XML::Simple;
use File::Basename;

use strict;
use POSIX;
use constant INTELHEX => 0;

use constant SCRIPT_NAME                  => "Mem_Dump.pl";
use constant SCRIPT_VERSION               => "2.30";
#use constant MEM_SIZE_OF_FEE_MARKER_AREA  => 96;
#use constant MEM_SIZE_OF_FEE_MARKER_AREA  => 192;
#use constant MEM_SIZE_OF_FEE_PAGE         => 8;
#use constant MEM_SIZE_OF_FEE_PAGE         => 16;
use constant MEM_SIZE_OF_FEE_MARKER       => 8;
use constant MEM_SIZE_OF_FEE_CHECKSUM     => 2;
use constant MEM_FEE_MARKER_PATTERN       => 0xCAFE;
use constant MEM_FEE_ERASED_MARKER        => 0x01;
use constant MEM_FEE_USED_MARKER          => 0x02;
use constant MEM_FEE_FULL_MARKER          => 0x03;
use constant MEM_FEE_ERASE_MARKER         => 0x04;
use constant MEM_FEE_START_MARKER         => 0x05;
use constant MEM_FEE_CLONE_MARKER         => 0x06;
use constant MEM_BLOCK_HEADER_SIZE        => 14;

# Block status flags
use constant MEM_BLOCK_STATUS_INVALIDATED  => 0x08;       # Bit 3
use constant MEM_BLOCK_STATUS_DOUBLE_CS    => 0x20;       # Bit 5
use constant MEM_BLOCK_STATUS_SECLEVEL     => 0x01;       # Bit 0
use constant MEM_BLOCK_STATUS_IGNOREBIT => 0x80;

use constant MEM_SIZE_OF_EEPROM_MARKER_AREA      => 64;
use constant MEM_SIZE_ADDRESS_MIGRATION_HEADER   => 32;
use constant MEM_SIZE_OF_EEPROM_MIGRATION_HEADER => 16;
use constant MEM_SIZE_OF_EEPROM_BLOCK_CHECKSUM   => 4;
use constant MEM_SIZE_OF_EEPROM_HEADER_CHECKSUM  => 2;
use constant MEM_EEPROM_BLOCK_HEADER_SIZE        => 16;
use constant MEM_SIZE_OF_EEPROM_PAGE             => 4;
use constant MEM_SIZE_OF_EEPROM_PAGE_TXT         => 8;

my $Mem_HexFormast = INTELHEX;

my $xml_Data_file = "fee_data.xml";
my $report_txt  = "fee_report.txt";
my $Report_file_s = "Fee_PageLayout.txt";
my $ReportDetails_file_s = "Fee_ContentDetails.txt";
my $Xml_ConfigFile_s = 'undef';

my @Mem_HexDumpFiles_a;
my @Mem_S19DumpFiles_a;
my @Mem_TxtDumpFiles_a;
my $Mem_MergedHexFile_s = "Mem_All_Hex.hex";
my $BlockOverlap_h;
my @RestBytes_a = ();
#my $BlockSizeOverlap_s;
my $UseHistory = 1;
my @Hex_EEEData;     
my $Hex_Base_Adr = ":02000004|:02000002|:020000048|:020000048FE1";
my $Hex_Data = ":";
my $Hex_EndLine = ":00000001FF";
my $File_FirstOpen = 0;
my $Options;
my $FeePageXMLFile = "NO_FILE";
my $Fee_ReqSector  = "NO_SECTOR";
my $XMLFile_s = "";
my $XML_BlockDescr_s;
my $Mem_ControllerType_s = "";
my $Mem_Format_s = 'HEX2XML';
my $Mem_Checksum_s = "CRC";
my $Flash_Use_Adr_s = "NO";
my @HexData = ();
my $HexString = "";
my $EepromUsed_s = 'NO';
my $Report_Details_s = 'NONE';
my $HexFileOverAllContent_s = "";

my %Mem_ControllerDescr = (
							IFX_DEVICE3 =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xAF000000,
			    						ENDADR   => 0xAF00FFFF                                     
								    },
								    SECTOR1 => 
								    {
									    STARTADR => 0xAF010000,
									    ENDADR   => 0xAF01FFFF
								    },
								    SECTOR2 => 
								    {
									    STARTADR => 0xAF020000,
									    ENDADR   => 0xAF02FFFF
								    },
								    SECTOR3 => 
								    {
									    STARTADR => 0xAF030000,
									    ENDADR   => 0xAF03FFFF
								    },
								    SECTOR4 => 
								    {
									    STARTADR => 0xAF040000,
									    ENDADR   => 0xAF04FFFF
								    },
								    SECTOR5 => 
								    {
									    STARTADR => 0xAF050000,
									    ENDADR   => 0xAF05FFFF
								    },
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',								
								Format           => 'LITTLEENDIAN'                                								
							},
							IFX_DEVICE4 =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xAF000000,
			    						ENDADR   => 0xAF01FFFF                                     
								    },
								    SECTOR1 => 
								    {
									    STARTADR => 0xAF020000,
									    ENDADR   => 0xAF03FFFF
								    },
								    SECTOR2 => 
								    {
									    STARTADR => 0xAF040000,
									    ENDADR   => 0xAF05FFFF
								    },
								    SECTOR3 => 
								    {
									    STARTADR => 0xAF060000,
									    ENDADR   => 0xAF07FFFF
								    },
								    SECTOR4 => 
								    {
									    STARTADR => 0xAF080000,
									    ENDADR   => 0xAF09FFFF
								    },
								    SECTOR5 => 
								    {
									    STARTADR => 0xAF0A0000,
									    ENDADR   => 0xAF0BFFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',								
								Format           => 'LITTLEENDIAN'                                								
							},
							IFX_HSM =>
							{
							    FlashLayout =>
								{
								    SECTOR0 =>
								    {
									    STARTADR => 0xAF110000,
								     	ENDADR   => 0xAF113FFF
								    },
								    SECTOR1 =>
								    {
									    STARTADR => 0xAF114000,
								     	ENDADR   => 0xAF117FFF
								    },
								    SECTOR2 =>
								    {
									    STARTADR => 0xAF118000,
								     	ENDADR   => 0xAF11BFFF
								    },
								    SECTOR3 =>
								    {
									    STARTADR => 0xAF11C000,
								     	ENDADR   => 0xAF11FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							JDP_DEVICE2 =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0x00800000,
			    						ENDADR   => 0x00803FFF
				    				},
					    			SECTOR1 => 
						    		{
							    		STARTADR => 0x00804000,
								    	ENDADR   => 0x00807FFF
								    },
								    SECTOR2 => 
								    {
									    STARTADR => 0x00808000,
									    ENDADR   => 0x0080BFFF
								    },
								    SECTOR3 => 
								    {
									    STARTADR => 0x0080C000,
								        ENDADR   => 0x0080FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => 'FF',
								Format           => 'BIGENDIAN'                                								
							},
							JDP_DEVICE3 =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0x00800000,
			    						ENDADR   => 0x0080FFFF
				    				},
					    			SECTOR1 => 
						    		{
							    		STARTADR => 0x00810000,
								    	ENDADR   => 0x0081FFFF
								    },
								    SECTOR2 => 
								    {
									    STARTADR => 0x00820000,
									    ENDADR   => 0x0082FFFF
								    },
								    SECTOR3 => 
								    {
									    STARTADR => 0x00830000,
									    ENDADR   => 0x0083FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => 'FF',
								Format           => 'BIGENDIAN'                                								
							},
							JDP_DEVICE4 =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0x00800000,
			    						ENDADR   => 0x0080FFFF
				    				},
					    			SECTOR1 => 
						    		{
							    		STARTADR => 0x00810000,
								    	ENDADR   => 0x0081FFFF
								    },
								    SECTOR2 => 
								    {
									    STARTADR => 0x00820000,
									    ENDADR   => 0x0082FFFF
								    },
								    SECTOR3 => 
								    {
									    STARTADR => 0x00830000,
									    ENDADR   => 0x0083FFFF
								    },
								    SECTOR4 => 
								    {
									    STARTADR => 0x00840000,
									    ENDADR   => 0x0084FFFF
								    },
								    SECTOR5 => 
								    {
									    STARTADR => 0x00850000,
									    ENDADR   => 0x0085FFFF
								    },
								    SECTOR6 => 
								    {
									    STARTADR => 0x00860000,
									    ENDADR   => 0x0086FFFF
								    },
								    SECTOR7 => 
								    {
									    STARTADR => 0x00870000,
									    ENDADR   => 0x0087FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => 'FF',
								Format           => 'BIGENDIAN'                                								
							},
							JDP_HSM =>
							{
							    FlashLayout =>
								{
								    SECTOR0 =>
								    {
									    STARTADR => 0x00680000,
								     	ENDADR   => 0x00683FFF
								    },
								    SECTOR1 =>
								    {
									    STARTADR => 0x00684000,
									    ENDADR   => 0x00687FFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => 'FF',
								Format           => 'BIGENDIAN'
							},
							TI_CARINA =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xF0200000,
			    						ENDADR   => 0xF0203FFF
				    				},
					    			SECTOR1 => 
						    		{
							    		STARTADR => 0xF0204000,
								    	ENDADR   => 0xF0207FFF
								    },
								    SECTOR2 => 
								    {
									    STARTADR => 0xF0208000,
									    ENDADR   => 0xF020BFFF
								    },
								    SECTOR3 => 
								    {
									    STARTADR => 0xF020C000,
									    ENDADR   => 0xF0210000
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => 'FF',
								Format           => 'LITTLEENDIAN'                                								
							},
							TI_GLADIATOR =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xF0200000,
			    						ENDADR   => 0xF0203FFF
				    				},
					    			SECTOR1 => 
						    		{
							    		STARTADR => 0xF0204000,
								    	ENDADR   => 0xF0207FFF
								    },
								    SECTOR2 => 
								    {
									    STARTADR => 0xF0208000,
									    ENDADR   => 0xF020BFFF
								    },
								    SECTOR3 => 
								    {
									    STARTADR => 0xF020C000,
									    ENDADR   => 0xF0210000
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => 'FF',
								Format           => 'LITTLEENDIAN'                                								
							},
							TI_CORONA =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xF0200000,
			    						ENDADR   => 0xF0200FFF
				    				},
					    			SECTOR1 => 
						    		{
							    		STARTADR => 0xF0201000,
								    	ENDADR   => 0xF0201FFF
								    },
								    SECTOR2 => 
								    {
									    STARTADR => 0xF0202000,
									    ENDADR   => 0xF0202FFF
								    },
								    SECTOR3 => 
								    {
									    STARTADR => 0xF0203000,
									    ENDADR   => 0xF0203FFF
								    },
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => 'FF',
								Format           => 'BIGENDIAN'                                								
							},
							MPC56XX =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0x00004000,
			    						ENDADR   => 0x0000FFFF
				    				},
					    			SECTOR1 => 
						    		{
							    		STARTADR => 0x00010000,
								    	ENDADR   => 0x0001BFFF
								    },
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => 'FF',
								Format           => 'BIGENDIAN'                                								
							},
							NEC_V850R1X_16K =>
							{
							    FlashLayout =>
								{
    								SECTOR0 =>
	    							{
		    							STARTADR => 0xFF204000,
			    						ENDADR   => 0xFF204FFF
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF205000,
			    						ENDADR   => 0xFF205FFF
								    },
    								SECTOR2 =>
	    							{
							    		STARTADR => 0xFF206000,
			    						ENDADR   => 0xFF206FFF
				     				},
					    			SECTOR3 =>
					 	    		{
							    		STARTADR => 0xFF207000,
			    						ENDADR   => 0xFF207FFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							NEC_V850R1X_16K_REDUCED =>
							{
							    FlashLayout =>
								{
    								SECTOR0 =>
	    							{
		    							STARTADR => 0xFF204000,
			    						ENDADR   => 0xFF204DFF
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF204E00,
			    						ENDADR   => 0xFF205BFF
								    },
    								SECTOR2 =>
	    							{
		    							STARTADR => 0xFF205C00,
			    						ENDADR   => 0xFF2069FF
				     				},
					    			SECTOR3 =>
					 	    		{
							    		STARTADR => 0xFF206A00,
			    						ENDADR   => 0xFF2077FF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							NEC_V850R1X_32K =>
							{
							    FlashLayout =>
								{
    								SECTOR0 =>
	    							{
		    							STARTADR => 0xFF200000,
			    						ENDADR   => 0xFF201FFF
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF202000,
			    						ENDADR   => 0xFF203FFF
								    },
    								SECTOR2 =>
	    							{
		    							STARTADR => 0xFF204000,
			    						ENDADR   => 0xFF205FFF
				     				},
					    			SECTOR3 =>
					 	    		{
							    		STARTADR => 0xFF206000,
			    						ENDADR   => 0xFF207FFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							NEC_V850R1X_32K_REDUCED =>
							{
							    FlashLayout =>
								{
    								SECTOR0 =>
	    							{
		    							STARTADR => 0xFF200000,
			    						ENDADR   => 0xFF201DFF
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF201E00,
			    						ENDADR   => 0xFF203BFF
								    },
    								SECTOR2 =>
	    							{
		    							STARTADR => 0xFF203C00,
			    						ENDADR   => 0xFF2059FF
				     				},
					    			SECTOR3 =>
					 	    		{
							    		STARTADR => 0xFF205A00,
			    						ENDADR   => 0xFF2077FF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'                                								
							},
							NEC_V850XX4_32K =>
							{
							    FlashLayout =>
								{
    								SECTOR0 =>
	    							{
		    							STARTADR => 0x02000000,
			    						ENDADR   => 0x02003FFF
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0x02004000,
								    	ENDADR   => 0x02007FFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 4,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							NEC_V850XX4_64K =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0x02000000,
			    						ENDADR   => 0x02007FFF
				     				},
					    			SECTOR1 => 
					 	    		{
							    		STARTADR => 0x02008000,
								    	ENDADR   => 0x0200FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 4,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'                                								
							},
							SPI_FLASH =>
							{
							    FlashLayout =>
								{
								    SECTOR0 => 
								    { 
									    STARTADR => 0x00000000,
								     	ENDADR   => 0x0000FFFF  

                                    
								    },
								    SECTOR1 => 
								    {
									    STARTADR => 0x10000000,
									    ENDADR   => 0x1000FFFF
								    }
								},
                                SizeOfMarkerArea => 192,
                                SizeOfFeePage    => 16,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'                                								
							},
							STV0991 =>
							{
							    FlashLayout =>
								{
								    SECTOR0 => 
								    { 
									    STARTADR => 0x40030000,
								     	ENDADR   => 0x4003FFFF  

                                    
								    },
								    SECTOR1 => 
								    {
									    STARTADR => 0x40040000,
									    ENDADR   => 0x4004FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => 'FF',
								Format           => 'LITTLEENDIAN'                                								
							},
							RENESAS_RH850P1X_DEVICE3 =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xFF200400,
			    						ENDADR   => 0xFF2042FF
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF204300,
			    						ENDADR   => 0xFF2081FF
								    },
    								SECTOR2 => 
	    							{
		    							STARTADR => 0xFF208200,
			    						ENDADR   => 0xFF20C0FF
				     				},
					    			SECTOR3 => 
					 	    		{
							    		STARTADR => 0xFF20C100,
			    						ENDADR   => 0xFF20FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							RENESAS_RH850P1X_DEVICE3_REDUCED =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xFF201400,
			    						ENDADR   => 0xFF204EFF
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF204F00,
			    						ENDADR   => 0xFF2089FF
								    },
    								SECTOR2 => 
	    							{
		    							STARTADR => 0xFF208A00,
			    						ENDADR   => 0xFF20C4FF
				     				},
					    			SECTOR3 => 
					 	    		{
							    		STARTADR => 0xFF20C500,
			    						ENDADR   => 0xFF20FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							RENESAS_RH850P1X_DEVICE4 =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xFF200400,
			    						ENDADR   => 0xFF2082FF
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF208300,
			    						ENDADR   => 0xFF2101FF
								    },
    								SECTOR2 => 
	    							{
		    							STARTADR => 0xFF210200,
			    						ENDADR   => 0xFF2180FF
				     				},
					    			SECTOR3 => 
					 	    		{
							    		STARTADR => 0xFF218100,
			    						ENDADR   => 0xFF21FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							RENESAS_RH850P1X_DEVICE4_REDUCED =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xFF201400,
			    						ENDADR   => 0xFF208EFF
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF208F00,
			    						ENDADR   => 0xFF2109FF
								    },
    								SECTOR2 => 
	    							{
		    							STARTADR => 0xFF210A00,
			    						ENDADR   => 0xFF2184FF
				     				},
					    			SECTOR3 => 
					 	    		{
							    		STARTADR => 0xFF218500,
			    						ENDADR   => 0xFF21FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							RENESAS_RH850P1X_DEVICE5 =>
							{
							    FlashLayout =>
								{
    								SECTOR0 => 
	    							{
		    							STARTADR => 0xFF200400,
			    						ENDADR   => 0xFF20637F
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF206380,
			    						ENDADR   => 0xFF20C2FF
								    },
    								SECTOR2 => 
	    							{
		    							STARTADR => 0xFF20C300,
			    						ENDADR   => 0xFF21227F
				     				},
					    			SECTOR3 => 
					 	    		{
							    		STARTADR => 0xFF212280,
			    						ENDADR   => 0xFF2181FF
								    },
    								SECTOR4 => 
	    							{
		    							STARTADR => 0xFF218200,
			    						ENDADR   => 0xFF21E17F
				     				},
					    			SECTOR5 => 
					 	    		{
							    		STARTADR => 0xFF21E180,
			    						ENDADR   => 0xFF2240FF
								    },
    								SECTOR6 => 
	    							{
		    							STARTADR => 0xFF224100,
			    						ENDADR   => 0xFF22A07F
				     				},
					    			SECTOR7 =>
					 	    		{
							    		STARTADR => 0xFF22A080,
			    						ENDADR   => 0xFF22FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'
							},
							RENESAS_RH850P1X_DEVICE5_REDUCED =>
							{
							    FlashLayout =>
								{
    								SECTOR0 =>
	    							{
		    							STARTADR => 0xFF201400,
			    						ENDADR   => 0xFF20717F
				     				},
					    			SECTOR1 =>
					 	    		{
							    		STARTADR => 0xFF207180,
			    						ENDADR   => 0xFF20CEFF
								    },
    								SECTOR2 =>
	    							{
		    							STARTADR => 0xFF20CF00,
			    						ENDADR   => 0xFF212C7F
				     				},
					    			SECTOR3 =>
					 	    		{
							    		STARTADR => 0xFF212C80,
			    						ENDADR   => 0xFF2189FF
								    },
    								SECTOR4 =>
	    							{
		    							STARTADR => 0xFF218A00,
			    						ENDADR   => 0xFF21E77F
				     				},
					    			SECTOR5 =>
					 	    		{
							    		STARTADR => 0xFF21E780,
			    						ENDADR   => 0xFF2244FF
								    },
    								SECTOR6 =>
	    							{
		    							STARTADR => 0xFF224500,
			    						ENDADR   => 0xFF22A27F
				     				},
					    			SECTOR7 =>
					 	    		{
							    		STARTADR => 0xFF22A280,
			    						ENDADR   => 0xFF22FFFF
								    }
								},
                                SizeOfMarkerArea => 96,
                                SizeOfFeePage    => 8,
								ErasePattern     => '00',
								Format           => 'LITTLEENDIAN'                                								
							}
						);			
			
my %XmlConfig;                      # hash, containing the complete configuration

&GetOptions ('hex=s',       \@Mem_HexDumpFiles_a,
             's19=s',       \@Mem_S19DumpFiles_a,
             'txt=s',       \@Mem_TxtDumpFiles_a,
             'xml=s',       \$XMLFile_s,
			 'format=s',    \$Mem_Format_s,
             'his=s',       \$UseHistory,
             'cpu=s',       \$Mem_ControllerType_s,
             'config=s',    \$Xml_ConfigFile_s,
             'checksum=s',  \$Mem_Checksum_s,
             'flashadr=s',  \$Flash_Use_Adr_s,
             'details=s',   \$Report_Details_s,
             'changelog!',  \&ChangeLog,
             'h!',          \&Help) ;

			 
my @Fee_SectorDescr_a = ();
my @Eeprom_SectorDescr_a = ();
my @Fee_RawData_a = ();
my @Eeprom_RawData_a = ();
my $Mem_ConfigDescr_s;
my $Mem_ConfigDetails_s;
my @Mem_HexDump_a = ();            # Array containing hex dumps
my $Mem_MergedFileName_s = "";

# **********************************************************************************************************************
# * Main starts here
# **********************************************************************************************************************
print show_bosch_symbol();

###############################################################
# Checking and setting some global things
###############################################################
if (!exists($Mem_ControllerDescr{$Mem_ControllerType_s})) {
    Mem_Log("ERROR: Cpu type $Mem_ControllerType_s not supported !", 0);
	Mem_Log("Following controller types are supported:", 0);
	foreach my $cputype_s (sort keys %Mem_ControllerDescr) {
        print "     ", $cputype_s, "\n";;
	}
	Mem_Log("Select one of the cpu types", 1);
}

my $MEM_SIZE_OF_FEE_MARKER_AREA  = $Mem_ControllerDescr{$Mem_ControllerType_s}{SizeOfMarkerArea};
my $MEM_SIZE_OF_FEE_PAGE         = $Mem_ControllerDescr{$Mem_ControllerType_s}{SizeOfFeePage};
my $MEM_ERASE_PATTERN            = $Mem_ControllerDescr{$Mem_ControllerType_s}{ErasePattern};
###############################################################
# Merging hex files, not supported yet
###############################################################
# Merging hex files
#Mem_MergeHexFiles(\@Mem_HexDumpFiles_a, $Mem_MergedHexFile_s);

###############################################################
# Parsing XML config from make
###############################################################
if ($Xml_ConfigFile_s ne 'undef') {
    Mem_ParseXmlConfig(\$Mem_ConfigDescr_s, $Xml_ConfigFile_s);
}

if ($Report_Details_s ne 'NONE') {
    Mem_ParseXmlConfig(\$Mem_ConfigDetails_s, $Report_Details_s);
}

###############################################################
# Evaluation of S19 hex dumps
###############################################################
# Reading hex files data from file list with hex dumps
if (uc($Mem_Format_s) eq "S192XML") {
    if (@Mem_S19DumpFiles_a) {
		Mem_Log("Converting s19 record to intel hex", 0);
        foreach my $files_s (@Mem_S19DumpFiles_a) {
		    Mem_ConvertHexFile("SREC2HEX",  $files_s);
			my $s19File_s = $files_s;
			#$s19File_s =~ s/.s19|.srec|..s.*//;
			$s19File_s =~ s/\..*//;
			$s19File_s .= ".hex";
			push @Mem_HexDumpFiles_a, $s19File_s;
        }
		# Now switch the mode to HEX2XML
		$Mem_Format_s = "HEX2XML"; 
	}
    else {
		Mem_Log("ERROR: Format HEX2XML is requested, but no hex file as input is given", 1);
    }
}


###############################################################
# Evaluation of hex dumps
###############################################################
# Reading hex files data from file list with hex dumps
if (uc($Mem_Format_s) eq "HEX2XML") {
    if (@Mem_HexDumpFiles_a) {
	    Mem_ParsingHexFiles(\@Mem_HexDumpFiles_a, \@Fee_RawData_a, $Mem_ControllerType_s, $Mem_MergedHexFile_s);
        foreach my $files_s (@Mem_HexDumpFiles_a) {
            my $tmpFile_s = $files_s;
            $tmpFile_s =~ s/\..*//;
            $Mem_MergedFileName_s .= $tmpFile_s."_";
        }
        $Mem_MergedFileName_s =~ s/_$//;
        $Report_file_s = $Mem_MergedFileName_s."_PageLayout.txt";    
        $xml_Data_file = $Mem_MergedFileName_s."_data.xml";
	}
    else {
		Mem_Log("ERROR: Format HEX2XML is requested, but no hex file as input is given", 1);
    }
}

###############################################################
# Evaluation of eeprom data
###############################################################
if ((uc($Mem_Format_s) eq "EEP2XML") || (uc($Mem_Format_s) eq "XML2EEP")){
    $EepromUsed_s = 'YES';
}

if (uc($Mem_Format_s) eq "XML2EEP") {
    if ($XMLFile_s eq "") {
		Mem_Log("ERROR: Format XML2EEp is requested, but no xml file as input is given", 1);
	}	
    Mem_Log("Converting xml to eeprom txt", 0);
    $XML_BlockDescr_s = Mem_ReadXMLFile($XMLFile_s);
	Mem_WriteEepromTxtFiles($XML_BlockDescr_s);
	exit;
}	


if (uc($EepromUsed_s) eq 'YES') {
	if (@Mem_TxtDumpFiles_a) {
        Mem_ParsingTxtFiles(\@Mem_TxtDumpFiles_a, \@Eeprom_RawData_a, 'EEPROM', $Mem_MergedHexFile_s);  
        Mem_EvaluateEepromHeader(\@Eeprom_SectorDescr_a, \@Eeprom_RawData_a);	
        Mem_EvalEepromData(\@Eeprom_SectorDescr_a);
	    # Merging data fom config xml file in block descriptor
        Mem_MergeConfigData(\@Eeprom_SectorDescr_a, \$Mem_ConfigDescr_s);

    	# Create report file
        $Report_file_s = "Eeprom_BlockLayout.txt";
	    Mem_GenerateEepromReport(\@Eeprom_SectorDescr_a, $Report_file_s);
	
    	# Create XML file with sector and block data information
	    $xml_Data_file = "Eeprom_data.xml";
        Mem_CreateDataXml(\@Eeprom_SectorDescr_a, $xml_Data_file);
	}
    else {
		Mem_Log("ERROR: Format EEP2XML is requested, but no txt file as input is given", 1);
    }	
    exit;
}

###############################################################
# Evaluation of txt data
###############################################################
# Reading txt files data from file list with hex dumps
if (uc($Mem_Format_s) eq "TXT2XML") {
	Mem_Log("Converting txt to xml", 0);
	if (@Mem_TxtDumpFiles_a) {
		$xml_Data_file = dirname($Mem_TxtDumpFiles_a[0])."\/".$xml_Data_file;
		Mem_ParsingTxtFiles(\@Mem_TxtDumpFiles_a, \@Fee_RawData_a, $Mem_ControllerType_s, $Mem_MergedHexFile_s);
        foreach my $files_s (@Mem_TxtDumpFiles_a) {
            my $tmpFile_s = $files_s;
            $tmpFile_s =~ s/\..*//;
            $Mem_MergedFileName_s .= $tmpFile_s."_";
        }
        $Mem_MergedFileName_s =~ s/_$//;
        $Report_file_s = $Mem_MergedFileName_s."_PageLayout.txt";    
        $xml_Data_file = $Mem_MergedFileName_s."_data.xml";

        }
	else {
		Mem_Log("ERROR: Format TXT2XML is requested, but no txt file as input is given", 1);
	}
}

###############################################################
# Evaluation of xml data
###############################################################
if (uc($Mem_Format_s) eq "XML2TXT") {
	if ($XMLFile_s ne "") {
		Mem_Log("Converting xml to txt", 0);
		$XML_BlockDescr_s = Mem_ReadXMLFile($XMLFile_s);
		Mem_WriteTxtFiles($XML_BlockDescr_s);
		exit;
	}
	else {
		Mem_Log("ERROR: Format XML2TXT is requested, but no xml file as input is given", 1);
	}	
}	

if (uc($Mem_Format_s) eq "XML2HEX") {
	if ($XMLFile_s ne "") {
		Mem_Log("Converting xml to hex", 0);
		$XML_BlockDescr_s = Mem_ReadXMLFile($XMLFile_s);
		Mem_WriteHexFiles($XML_BlockDescr_s);
		exit;
	}
	else {
		Mem_Log("ERROR: Format XML2TXT is requested, but no xml file as input is given", 1);
	}	
}	

# Creating test data, only for debugging
#Mem_CreateTestData(\@Fee_SectorDescr_a);

# Sector detection
Mem_DetectSectors(\@Fee_SectorDescr_a, \@Fee_RawData_a);

# Sorting sectors
@Fee_SectorDescr_a = Mem_SortSectors(\@Fee_SectorDescr_a);

# Evaluation of data
Mem_EvalData(\@Fee_SectorDescr_a);

# Merging data fom config xml file in block descriptor
Mem_MergeConfigData(\@Fee_SectorDescr_a, \$Mem_ConfigDescr_s);

# Compressing data
Mem_CompressData(\@Fee_SectorDescr_a, $Mem_MergedFileName_s, $UseHistory);

# Create XML file with sector and block data information
Mem_CreateDataXml(\@Fee_SectorDescr_a, $xml_Data_file);

# Create report file
Mem_GenerateReport(\@Fee_SectorDescr_a, $Report_file_s);

# Create report with details
if ($Report_Details_s ne 'NONE') {
    Mem_GenerateReportDetails(\@Fee_SectorDescr_a, \$Mem_ConfigDetails_s, $ReportDetails_file_s);
}

################################################################################################################
# Function for detecting sector state
# param:  \sector information
# return: none
################################################################################################################
sub Mem_DetectSectors {
	my ($SectorInfo_a, $rawData_a) = @_;
	my $sectorCnt_s = 0;
	my @page_a;
	my $headerInfo_h;
    my @dataInfo_a;

    foreach my $tmp (@{$rawData_a}) {   
		# Take from sector the address range for sector markers
        my @hexTmp_a = @{$$tmp->{Data}};
        my $dataLen_s = @hexTmp_a;
		@page_a = @hexTmp_a[0..$MEM_SIZE_OF_FEE_MARKER_AREA-1];
		$headerInfo_h = {};
        $headerInfo_h->{SectorStartAdr} = $$tmp->{SectorStartAdr};
    	Mem_DetectMarker(\@page_a, \$headerInfo_h, $sectorCnt_s++);
		@dataInfo_a = ();
        @dataInfo_a = @hexTmp_a[$MEM_SIZE_OF_FEE_MARKER_AREA..$dataLen_s-1];
		my @localData_a = @dataInfo_a; 
		$headerInfo_h->{Link2Data} = \@localData_a;
        push @{$SectorInfo_a}, $headerInfo_h;
    }

}
################################################################################################################
# Function for evaluation eeprom header
# param:  \sector information
# return: none
################################################################################################################
sub Mem_EvaluateEepromHeader {
	my ($SectorInfo_a, $rawData_a) = @_;
	my $sectorCnt_s = 0;
	my @page_a = ();
	my @pageSize_a = ();
	my $headerInfo_h;
    my @dataInfo_a = ();
    my $checkSumCalc_s;
    my $checkSumExp_s;
	my $startValCS_s;
    my $headerInfo_h;
	
    foreach my $tmp (@{$rawData_a}) {   
    # Take from sector the address range for sector markers
        my @hexTmp_a = @{$$tmp->{Data}};
        my $dataLen_s = @hexTmp_a;
        @page_a = @hexTmp_a[0..MEM_SIZE_OF_EEPROM_MIGRATION_HEADER-1];
		@pageSize_a   = @hexTmp_a[MEM_SIZE_ADDRESS_MIGRATION_HEADER..(MEM_SIZE_ADDRESS_MIGRATION_HEADER+8)];
	    $headerInfo_h = {};
  	    $headerInfo_h->{Status} = "NONE";
   	    $headerInfo_h->{MigrationMarker}   = "NOT_SET";
	    $headerInfo_h->{MigrationStartAdr} = "NOT_SET";
	    $headerInfo_h->{MigrationEndAdr}   = "NOT_SET";
	    $headerInfo_h->{MigrationStartOff} = "NOT_SET";
	    $headerInfo_h->{MigrationHeaderCS} = "NOT_SET";
	    $headerInfo_h->{EepromSize} = "NOT_SET";
		$headerInfo_h->{EepromDetectedSize} = "NOT_SET";
	    $startValCS_s = 0xCAFE;

	    $checkSumCalc_s = Mem_CRC16(\@page_a, (MEM_SIZE_OF_EEPROM_MIGRATION_HEADER - MEM_SIZE_OF_EEPROM_HEADER_CHECKSUM), $startValCS_s);
        $checkSumExp_s = (hex($page_a[15]) << 8) | (hex($page_a[14]));
		#printf ("%X", $checkSumCalc_s);
		#print $checkSumExp_s;exit;
        if ($checkSumCalc_s == $checkSumExp_s) {
            $headerInfo_h->{Status} = "VALID";
			$headerInfo_h->{SectorNumber} = $sectorCnt_s;
            my $tmpHex = (hex($page_a[3]) << 24) | (hex($page_a[2]) << 16) | (hex($page_a[1]) << 8) | (hex($page_a[0]));
            $headerInfo_h->{MigrationMarker} = Dez2Hex($tmpHex) ;
            $tmpHex = (hex($page_a[7]) << 24) | (hex($page_a[6]) << 16) | (hex($page_a[5]) << 8) | (hex($page_a[4]));
            $headerInfo_h->{MigrationStartAdr} = Dez2Hex($tmpHex);
            $tmpHex = (hex($page_a[11]) << 24) | (hex($page_a[10]) << 16) | (hex($page_a[9]) << 8) | (hex($page_a[8]));
            $headerInfo_h->{MigrationEndAdr} = Dez2Hex($tmpHex);
            $tmpHex = (hex($page_a[13]) << 8) | (hex($page_a[12]));
            $headerInfo_h->{MigrationStartOff} = Dez2Hex($tmpHex);
            $headerInfo_h->{MigrationHeaderCS} = Dez2Hex($checkSumExp_s);
     	    $headerInfo_h->{EepromSize} = $dataLen_s;
			
			#read detected size of EEPROM 
			$checkSumCalc_s = Mem_CRC16(\@pageSize_a, 2, $startValCS_s);
			$checkSumExp_s = (hex($pageSize_a[3]) << 8) | (hex($pageSize_a[2]));
			if ($checkSumCalc_s == $checkSumExp_s) {
				$headerInfo_h->{EepromDetectedSize} = (hex($pageSize_a[1]) << 8) | (hex($pageSize_a[0]));
				$headerInfo_h->{EepromDetectedSize} = $headerInfo_h->{EepromDetectedSize} * 1024;
			}
			
            #push @{$SectorInfo_a}, $headerInfo_h;
            @dataInfo_a = @hexTmp_a[MEM_SIZE_OF_EEPROM_MARKER_AREA..$dataLen_s-1];
		    $headerInfo_h->{Link2Data} = \@dataInfo_a;
            push @{$SectorInfo_a}, $headerInfo_h;
		}
		$sectorCnt_s++;
    }
}

################################################################################################################
# Function for evaluation of block data
# param:  \sector information
# return: none
################################################################################################################
sub Mem_EvalData {
	my ($SectorInfo_a) = @_;
	my $startAdr;
	my $endAdr;
	my $sectorCnt_s = 0;
	my @hexTmp_a;
	my @page_a;
	my $headerInfo_h;
	my @blockInfo_a;
	my @ar;
    my @dataInfo_a;

	foreach my $tmp (@{$SectorInfo_a}) {
		@dataInfo_a = ();
		@blockInfo_a = ();
        @dataInfo_a = @{$tmp->{Link2Data}};	
        my $startAdr_s = $tmp->{SectorStartAdr} + $MEM_SIZE_OF_FEE_MARKER_AREA;
		Mem_ScanBlocks(\@dataInfo_a, \@blockInfo_a, $startAdr_s);
        push @{$tmp->{Blocks}}, @blockInfo_a;
        $tmp->{Link2Data} = ();
	}
}

################################################################################################################
# Function for evaluation of block data
# param:  \sector information
# return: none
################################################################################################################
sub Mem_EvalEepromData {
	my ($SectorInfo_a) = @_;
	my $startAdr;
	my $endAdr;
	my $sectorCnt_s = 0;
	my @hexTmp_a;
	my @page_a;
	my $headerInfo_h;
	my @blockInfo_a;
	my @ar;
    my @dataInfo_a;

	foreach my $tmp (@{$SectorInfo_a}) {
		@dataInfo_a = ();
		@blockInfo_a = ();
        @dataInfo_a = @{$tmp->{Link2Data}};	
        my $startAdr_s = $tmp->{SectorStartAdr} + MEM_SIZE_OF_EEPROM_MARKER_AREA;
		Mem_ScanEepromBlocks(\@dataInfo_a, \@blockInfo_a, $startAdr_s);
        push @{$tmp->{Blocks}}, @blockInfo_a;
        $tmp->{Link2Data} = ();
	}
}

################################################################################################################
# Function for scanning data for in eeprom.
# param:  \array with block data
# param:  \block info
# return: none
################################################################################################################
sub Mem_ScanEepromBlocks {
	my ($blockData_a, $blockInfo_a, $startAdr_s) = @_;    
	my @blockHeader_a;
	my @localBlockData_a;
    my $localBLockInfo_s = {};
    my $byteCnt_s = 0;
	my $headerCheckSumCalc_s;
	my $headerCheckSumExp_s;
	my $blockCheckSumCalc_s;
	my $blockCheckSumExp_s;
	my $startValCS_s;
	my $blocklen_s;
	my $blockID;
	my $blockFlags;
    my $blockVersion_s;
	
    foreach my $byte (@{$blockData_a}) {
        # Take out block header info from data array
        @blockHeader_a = @{$blockData_a}[$byteCnt_s..$byteCnt_s + MEM_EEPROM_BLOCK_HEADER_SIZE -1];   
		$startValCS_s = 0xCAFE;
        # Check if this is a block header
        $localBLockInfo_s = {};
		if ((($blockHeader_a[0] eq 'AF')) && (($blockHeader_a[1] eq 'FE')) && (($blockHeader_a[2] eq '80'))) {
	        # Calculate header checksum
			$headerCheckSumCalc_s = Mem_CRC16(\@blockHeader_a, (MEM_EEPROM_BLOCK_HEADER_SIZE - MEM_SIZE_OF_EEPROM_HEADER_CHECKSUM - MEM_SIZE_OF_EEPROM_BLOCK_CHECKSUM), $startValCS_s);
            $headerCheckSumExp_s = (hex($blockHeader_a[11]) << 8) | (hex($blockHeader_a[10]));
		    # Header checksum valid
			if ($headerCheckSumCalc_s == $headerCheckSumExp_s) {			
			    # Store start address of this block
				$localBLockInfo_s->{BlockStartAdr} = $byteCnt_s + MEM_SIZE_OF_EEPROM_MARKER_AREA;								
			    # Increment index by header length
				$byteCnt_s += MEM_EEPROM_BLOCK_HEADER_SIZE;
                # Take block length from header
				$blocklen_s = (hex($blockHeader_a[7]) << 8) | (hex($blockHeader_a[6]));       
                # Take date according to block length
				@localBlockData_a = @{$blockData_a}[$byteCnt_s..$byteCnt_s + $blocklen_s -1];   
                # Calculate block checksum
				$blockID = (hex($blockHeader_a[5]) << 8) | (hex($blockHeader_a[4]));       
				#$blockCheckSumCalc_s = Mem_CRC32(\@localBlockData_a, $blocklen_s, $headerCheckSumExp_s);
				$blockCheckSumCalc_s = Mem_CRC32(\@localBlockData_a, $blocklen_s, $blockID);
                $blockCheckSumExp_s = ((hex($blockHeader_a[15]) << 24) | (hex($blockHeader_a[14]) << 16) | (hex($blockHeader_a[13]) << 8)  | (hex($blockHeader_a[12])));
		        
    			$blockFlags = hex($blockHeader_a[3]);       
				$blockVersion_s = (hex($blockHeader_a[9]) << 8) | (hex($blockHeader_a[8]));       
                $localBLockInfo_s->{BlockID} = $blockID;
                $localBLockInfo_s->{BlockName} = "UNKNOWN";
                $localBLockInfo_s->{BlockStorage} = "Eeprom";
                $localBLockInfo_s->{BlockFlags} = $blockFlags;
                $localBLockInfo_s->{BlockCRC} = $blockCheckSumCalc_s;
                $localBLockInfo_s->{BlockCRC2} = "None";
                $localBLockInfo_s->{BlockHeaderCRC} = $headerCheckSumCalc_s;
                $localBLockInfo_s->{BlockLen} = $blocklen_s;
                $localBLockInfo_s->{BlockVersion} = $blockVersion_s;
                push @{$localBLockInfo_s->{BlockData}}, @localBlockData_a;

   	 		    # Increment index by block length of actual block
        		$byteCnt_s += $blocklen_s;
                # Align to eeprom page size
                if ($byteCnt_s % MEM_SIZE_OF_EEPROM_PAGE != 0) {
                    $byteCnt_s += (MEM_SIZE_OF_EEPROM_PAGE - ($byteCnt_s % MEM_SIZE_OF_EEPROM_PAGE));
	   	        }	
                         
			    # if block checksum valid
     		    if ($blockCheckSumCalc_s == $blockCheckSumExp_s) {
     		        $localBLockInfo_s->{BlockStatus} = "VALID";
				}	
				else {
                    $localBLockInfo_s->{BlockStatus} = "IN_VALID";				
                    # Check if block is invalidated
                    if ($localBLockInfo_s->{BlockFlags} & MEM_BLOCK_STATUS_INVALIDATED) {
                        $localBLockInfo_s->{BlockStatus} = "INVALIDATED";
                    }
					else {
					    if ($blockCheckSumExp_s == $headerCheckSumExp_s) {
                            $localBLockInfo_s->{BlockStatus} = "NO_DATA";
					    }
					}	
				}	
                push @{$blockInfo_a}, $localBLockInfo_s;
		    }
			else {
				$byteCnt_s += MEM_EEPROM_BLOCK_HEADER_SIZE;
			}
		}	
    }
}

################################################################################################################
# Function for generating report file.
# param:  \Content of XML file.
# return: none
################################################################################################################
sub Mem_GenerateReport {
    my ($sectorDescr, $ReportFileName_s) = @_;    

    my $InfoHeader_s =  <<HEADERINFO;	
+ --------------------------------------------------------------------------------------------------------------+
|                                                                                                               |
|  T H E   M E M - T O O L S   A R E   F O R   R O B E R T   B O S C H   I N T E R N A L   U S E   O N L Y !!!  |
|                                                                                                               |
+---------------------------------------------------------------------------------------------------------------+
HEADERINFO

    
    my $Header1_s = "+----------+------------------------------------+-------------------------+---------------+----------------------+-------------------------+--------------------+----------------------+\n";
    my $BlockCnt_s = 0;
    my $ReportFile_s = $InfoHeader_s."\n";
    my $sectorInfo_s = "";
    my $AddInfo_s;
    my $UseTxtFormat_s = "no";
    my $flashAdr_s;
    my $CRC2_s;
    my $SecLevel_s;
    my $oldBlock_s;
	my $oldChecksum_s;
	my $CheckDouble_s = 0;
	my $FoundOverlapSector_s = 0;
	
    if (uc($Flash_Use_Adr_s) eq "YES") {
        $Header1_s = "+----------+---------------------------------------------------+-------------------------+----------------+------+-------------------+--------------------+------------------+---------------------+----------------+\n";
	}
    else {
        $Header1_s = "+----------+---------------------------------------------------+----------------+------+-------------------+--------------------+---------------+------------------+----------------+\n";
    }

    foreach my $tmp (@{$sectorDescr}) {
        $sectorInfo_s = "\n\n\n+-----------------------------------------------------------------+\n";    
        $sectorInfo_s .= sprintf "| SectorNumber:  %15s | Erased marker: %15s |\n", $tmp->{SectorNumber}, $tmp->{Erased_Marker};
        $sectorInfo_s .= sprintf "| OffsetAdr:     %15s | Start Marker:  %15s |\n", sprintf("0x%X", $tmp->{OffsetStartAdr}), $tmp->{Start_Marker};
        $sectorInfo_s .= sprintf "| Sector Status: %15s | Used Marker:   %15s |\n", $tmp->{Status}, $tmp->{Used_Marker};
        $sectorInfo_s .= sprintf "| SectorCounter: %15s | Full Marker:   %15s |\n", $tmp->{SectorCounter}, $tmp->{Full_Marker}; $tmp->{Erase_Marker};
        $sectorInfo_s .= sprintf "| SectorStart:   %15s | Erase Marker:  %15s |\n", sprintf("0x%X", $tmp->{SectorStartAdr}), $tmp->{Erase_Marker};
        $sectorInfo_s .= sprintf "|                %15s | Clone Marker:  %15s |\n", "", $tmp->{Clone_Marker};
        $sectorInfo_s .= "+-----------------------------------------------------------------+\n";    
        $sectorInfo_s .= $Header1_s;
        foreach my $tmpBlock (@{$tmp->{Blocks}}) {
            $AddInfo_s = "";
            if ((exists($tmpBlock->{BlockOverlap})) && ($tmpBlock->{BlockOverlap} eq "YES")) {
                $AddInfo_s = "Block overlap to next sector";    
				$FoundOverlapSector_s = 1;
            }
            else {
                $AddInfo_s = "";
            }            
            # Wo kommt die null her fuer ueberlappende Sektoren
			if (($tmpBlock->{BlockCRC2} ne "None") && ($tmpBlock->{BlockCRC2} ne "0")) {
                if ($tmpBlock->{BlockCRC} == $tmpBlock->{BlockCRC2}) {
                    $AddInfo_s = "";
                }
                else {
					$AddInfo_s = 'Data Changed';
                }
            }
            my $blockLen_s = $tmpBlock->{BlockLen}." (0x".sprintf("%X", $tmpBlock->{BlockLen}).")";

            if ($tmpBlock->{BlockCRC2} eq "None") {
                $CRC2_s = $tmpBlock->{BlockCRC2};
            }
            else {
                $CRC2_s = Dez2Hex($tmpBlock->{BlockCRC2});
            }
			
			if ($CheckDouble_s == 1) {
			    #if (($oldBlock_s ne $tmpBlock->{BlockName}) && ($SecLevel_s == 2)) {
			    if (($oldChecksum_s ne $tmpBlock->{BlockCRC}) && ($SecLevel_s == 2)) {
    				$tmpBlock->{Warning} = "Second copy for block above ($oldBlock_s) is missing";
        			$oldBlock_s = $tmpBlock->{BlockName};                 
			        $CheckDouble_s = 0;
				}
			}
			if ($tmpBlock->{BlockFlags} & MEM_BLOCK_STATUS_SECLEVEL){
				$SecLevel_s = 2; 
			}
			else{
				$SecLevel_s = 1;    
			}
			if (($tmpBlock->{BlockFlags} & MEM_BLOCK_STATUS_SECLEVEL) && ($FoundOverlapSector_s == 0)){
    			$oldBlock_s = $tmpBlock->{BlockName};                 
				$oldChecksum_s = $tmpBlock->{BlockCRC};
				if ($CheckDouble_s == 0) {
			        $CheckDouble_s = 1;
				}	
				else {
					if (($oldBlock_s eq $tmpBlock->{BlockName}) && ($oldChecksum_s != $tmpBlock->{BlockCRC})) {
						$CheckDouble_s = 1;
					}
					else {
						$CheckDouble_s = 0;
						$FoundOverlapSector_s = 0;
					}			
				}
				
			}
			else {
				$CheckDouble_s = 0;				
			}
            $AddInfo_s .= $tmpBlock->{Warning};
			# printf ("Bit7 D1\n");
			#CRC is not matching check the Bit7 of the block status is set 
			#if so then print the info that the blcok is testr written
			if((($tmpBlock->{BlockFlags})&MEM_BLOCK_STATUS_IGNOREBIT)!=0 ){
					  
			    printf ("Bit7is set: Mem_GenerateReport 1 \n");
				$AddInfo_s = "Tester written Block IN EOL, Bit 7 in Block status is set";
				#$Bit7_InBlockstatus_s= 0;
			}
			
            if (uc($Flash_Use_Adr_s) eq "YES") {
                # In txt format calculate the flash address to line number in txt file.
                if ($Mem_Format_s eq "TXT2XML") {
                    $flashAdr_s = ($tmpBlock->{FlashAdr} - $tmp->{SectorStartAdr} + 8) / 8;
                }
                else {
                    $flashAdr_s = Dez2Hex($tmpBlock->{FlashAdr});
                }                
                $sectorInfo_s .= sprintf "|Nr: %5s |Name:%45s |FlashAdress:%12s |PersId:%8s |SL:%2s |Len:%14s |Status:%12s |HeaderCRC:%7s |BlockCRC:%11s |ROB:%11s |  %s\n", 
                                                               $BlockCnt_s, 
                                                               $tmpBlock->{BlockName}, 
                                                               $flashAdr_s, 
                                                               Dez2Hex($tmpBlock->{BlockID}), 
															   $SecLevel_s,
                                                               $blockLen_s,
                                                               $tmpBlock->{BlockStatus}, 
                                                               Dez2Hex($tmpBlock->{BlockHeaderCRC}), 
                                                               Dez2Hex($tmpBlock->{BlockCRC}),
                                                               $CRC2_s,
                                                               $AddInfo_s;
            }
            else {
                $sectorInfo_s .= sprintf "|Nr: %5s |Name:%45s |PersId:%8s |SL:%2s |Len:%14s |Status:%12s |Header:%7s |Block:%11s |ROB:%11s | %s\n", 
                                                               $BlockCnt_s, 
                                                               $tmpBlock->{BlockName}, 
                                                               Dez2Hex($tmpBlock->{BlockID}), 
															   $SecLevel_s,
                                                               $blockLen_s,
                                                               $tmpBlock->{BlockStatus}, 
                                                               Dez2Hex($tmpBlock->{BlockHeaderCRC}), 
                                                               Dez2Hex($tmpBlock->{BlockCRC}),
                                                               $CRC2_s,
                                                               $AddInfo_s;
            }
            $BlockCnt_s++;
        }
        $ReportFile_s .= $sectorInfo_s;
        if (uc($Flash_Use_Adr_s) eq "YES") {
            $ReportFile_s .= "+----------+---------------------------------------------------+-------------------------+----------------+------+-------------------+--------------------+------------------+---------------------+----------------+\n";
        }
        else {
            $ReportFile_s .= "+----------+---------------------------------------------------+----------------+------+-------------------+--------------------+---------------+------------------+----------------+\n";
        }
    }

    print "# Writing report file $ReportFileName_s with layout information ...\n";
	open (REPORT, "> $ReportFileName_s") or die "can not open $ReportFileName_s";
	print REPORT $ReportFile_s;
	close(REPORT);

}

################################################################################################################
# Function for generating report file.
# param:  \Content of XML file.
# return: none
################################################################################################################
sub Mem_GenerateEepromReport {
    my ($sectorDescr, $ReportFileName_s) = @_;    

    my $InfoHeader_s =  <<HEADERINFO;	
+ --------------------------------------------------------------------------------------------------------------+
|                                                                                                               |
|  T H E   M E M - T O O L S   A R E   F O R   R O B E R T   B O S C H   I N T E R N A L   U S E   O N L Y !!!  |
|                                                                                                               |
+---------------------------------------------------------------------------------------------------------------+
HEADERINFO

    
    my $Header1_s = "+----------+--------------------------------------------------------+-----------------+----------------------+----------------------+-----------------+-------------------------+--------------------+----------------------+\n";
    my $BlockCnt_s = 0;
    my $ReportFile_s = $InfoHeader_s."\n";
    my $sectorInfo_s = "";
    my $AddInfo_s;
    my $UseTxtFormat_s = "no";
    my $flashAdr_s;

    foreach my $tmp (@{$sectorDescr}) {
        $sectorInfo_s = "\n\n\n+------------------------------------------+\n";    
        $sectorInfo_s .= sprintf "| Header Status:           %15s |\n",  $tmp->{Status};
        $sectorInfo_s .= sprintf "| Migration Marker:        %15s |\n",  $tmp->{MigrationMarker};
        $sectorInfo_s .= sprintf "| Migration start address: %15s |\n",  $tmp->{MigrationStartAdr};
        $sectorInfo_s .= sprintf "| Migration end address:   %15s |\n",  $tmp->{MigrationEndAdr};
        $sectorInfo_s .= sprintf "| Migration start offset:  %15s |\n",  $tmp->{MigrationStartOff};
        $sectorInfo_s .= sprintf "| Migration header cs:     %15s |\n",  $tmp->{MigrationHeaderCS};
        $sectorInfo_s .= sprintf "| Eeprom Size:             %15s |\n",  $tmp->{EepromSize};
		$sectorInfo_s .= sprintf "| Eeprom Detected Size:    %15s |\n",  $tmp->{EepromDetectedSize};
        $sectorInfo_s .= "+------------------------------------------+\n";    
        $sectorInfo_s .= $Header1_s;
        foreach my $tmpBlock (@{$tmp->{Blocks}}) {
		if ((exists($tmpBlock->{BlockOverlap})) && ($tmpBlock->{BlockOverlap} eq "YES")) {
                $AddInfo_s = "Block overlap to next sector";    
            }
            else {
                $AddInfo_s = "";
            }            
            my $blockLen_s = $tmpBlock->{BlockLen}." (0x".sprintf("%X", $tmpBlock->{BlockLen}).")";
                $sectorInfo_s .= sprintf "|Nr: %5s |BlockName:%45s |BlockId:%8s |Length:%14s |BlockAddress:%8s |Version:%8s |BlockStatus:%12s |HeaderCRC:%9s |BlockCRC:%12s |  %s\n", 
                                                               $BlockCnt_s, $tmpBlock->{BlockName}, 
                                                               Dez2Hex($tmpBlock->{BlockID}), 															   
                                                               $blockLen_s,
															   Dez2Hex($tmpBlock->{BlockStartAdr}),
                                                               $tmpBlock->{BlockVersion}, 
                                                               $tmpBlock->{BlockStatus}, 
                                                               Dez2Hex($tmpBlock->{BlockHeaderCRC}), 
                                                               Dez2Hex($tmpBlock->{BlockCRC}),
                                                               $AddInfo_s;
            $BlockCnt_s++;
        }
        $ReportFile_s .= $sectorInfo_s;
        $ReportFile_s .= "+----------+--------------------------------------------------------+-----------------+----------------------+----------------------+-----------------+-------------------------+--------------------+----------------------+\n";
    }

    print "# Writing report file $ReportFileName_s with layout information ...\n";
	open (REPORT, "> $ReportFileName_s") or die "can not open $ReportFileName_s";
	print REPORT $ReportFile_s;
	close(REPORT);

}

################################################################################################################
# Function for writing hex files.
# param:  \Content of XML file.
# return: none
################################################################################################################
sub Mem_WriteHexFiles {
	my ($XMLDescr_s) = @_;
    my $typeOfData_s = ref($XMLDescr_s->{MEM_SECTOR});
    my $sector_h;

    if ($typeOfData_s eq 'ARRAY') {
		foreach $sector_h (@{$XMLDescr_s->{MEM_SECTOR}}) {
            Mem_WriteOneSector($sector_h);
		}
	}
	else {
        $sector_h = $XMLDescr_s->{MEM_SECTOR};
        Mem_WriteOneSector($sector_h);
	}
	print "# Writing hex file for all sectors HexFileForAllSectors.hex ...\n";
	$HexFileOverAllContent_s .= ":00000001FF";
	open (HEXDATA, "> HexFileForAllSectors.hex") or die "can not open HexFileForAllSectors.hex";
	print HEXDATA $HexFileOverAllContent_s;
	close(HEXDATA);
}

################################################################################################################
# Function for writing one sector with hex file content.
# param:  \Content of XML file.
# return: none
################################################################################################################
sub Mem_WriteOneSector {
    my ($sector_s) = @_;
	my @txtFileContent_a = ();
    my $hexFileContent_s = "";
    my $txtBlockContent_s = "";
    my $tmpFileContent_s;
  	my $HexEndString_s = ":00000001FF";
    my $hexAddress_s;
    my $file2Write;

    @txtFileContent_a = Mem_WriteTxtMarker($sector_s, "ARRAY");
    $hexAddress_s = hex($sector_s->{MEM_SECTOR_STARTADR});

    $hexAddress_s = Mem_FormatTxt2Hex(\@txtFileContent_a, \$tmpFileContent_s, $hexAddress_s, "PRINT");
    $hexFileContent_s = $tmpFileContent_s;
	$txtBlockContent_s = Mem_WriteTxtBlock($sector_s);
    $txtBlockContent_s =~ s/\n//g;
    @txtFileContent_a = split(//, $txtBlockContent_s);
    my @rawData_a = ();
    my $len = @txtFileContent_a;
    my $tmp;
    my $tmpValue;
    for ($tmp=0; $tmp < $len; $tmp++) {
        $tmpValue = (join('',$txtFileContent_a[$tmp], $txtFileContent_a[$tmp+1]));
        push @rawData_a, $tmpValue;
        $tmp++;
    }
    $hexAddress_s = Mem_FormatTxt2Hex(\@rawData_a, \$tmpFileContent_s,  $hexAddress_s, "NO_PRINT");
    $hexFileContent_s .= $tmpFileContent_s;
    $hexFileContent_s .= $HexEndString_s;
	$file2Write = "sector_".$sector_s->{MEM_SECTOR_NUMBER}.".hex";
	print "# Writing hex $file2Write ...\n";
	open (HEXDATA, "> $file2Write") or die "can not open $file2Write";
	print HEXDATA $hexFileContent_s;
	close(HEXDATA);
	
	# Generate data for complete hex file
	my $tmpSingleHexFile_s = $hexFileContent_s;
	$tmpSingleHexFile_s =~ s/:00000001FF//;
	$HexFileOverAllContent_s .= $tmpSingleHexFile_s;
}

################################################################################################################
# Function for formatting txt to hex format.
# param:  \Array of txt data
# return: String with hex content
################################################################################################################
sub Mem_FormatTxt2Hex {
    my $hexArray_a  = $_[0];
    my $HexString_s = $_[1];
    my $startAdr_s  = $_[2];
    my $print_s     = $_[3];
    my $HexLineLen_s = 32;
    my $HexLine_s    = "";
    my $relAdr_s;
    my $count_s      = 0;
    my $HexCS;
    my $baseAdr_s = ":02000004";
    my $tmpBase_s;
    my $segmetAdr_s;
    my $adrHexLine_s;

#:02000004AF103B
    $$HexString_s  = "";

    # Calculate segmegt address
    $tmpBase_s = $startAdr_s;
    $adrHexLine_s = ($startAdr_s);
    $tmpBase_s =~s/0x//;
    $relAdr_s = ($tmpBase_s & 0x0000FFFF);
    $tmpBase_s = ($tmpBase_s & 0xFFFF0000) >> 16;
#    $tmpBase_s =~ m/([0-9-A-F]{4})/;
    $segmetAdr_s = $baseAdr_s.sprintf("%04X", $tmpBase_s);
    $HexCS = HexCalculateCS($segmetAdr_s, 6);


    if ($print_s eq "PRINT") { 
        $$HexString_s = $segmetAdr_s.$HexCS."\n";
    }
    foreach my $byte (@{$hexArray_a}) {
        $HexLine_s .= $byte;
        $count_s++;
        if ($count_s < $HexLineLen_s) {
        }    
        else {
            $HexLine_s = ":".sprintf("%X", $HexLineLen_s).sprintf("%04X", $relAdr_s)."00".$HexLine_s;            
            $HexCS = HexCalculateCS($HexLine_s, $HexLineLen_s);
            $HexLine_s .= $HexCS;
            $HexLine_s = $HexLine_s;
            $count_s = 0;
            $HexLine_s .= "\n";
            $$HexString_s .= $HexLine_s;
            $HexLine_s = "";
            #$adrHexLine_s += $relAdr_s; 
            $adrHexLine_s += $HexLineLen_s; 
            $relAdr_s += $HexLineLen_s;
            if ($relAdr_s >= 0xFFFF) {
                $tmpBase_s += 1;
                $segmetAdr_s = $baseAdr_s.sprintf("%X", $tmpBase_s);
                $HexCS = HexCalculateCS($segmetAdr_s, 6);
                $$HexString_s .= $segmetAdr_s.$HexCS."\n";
                $relAdr_s = 0;
            }
        }

    }
    if ($count_s != 0) {
        # if less bytes than hex line length then fill with 0x00
    	for (my $tmp = $count_s; $tmp < $HexLineLen_s; $tmp++) {
			$HexLine_s .= $MEM_ERASE_PATTERN;
		}
		$HexLine_s = ":".sprintf("%X", $HexLineLen_s).sprintf("%04X", $relAdr_s)."00".$HexLine_s;            
        $HexCS = HexCalculateCS($HexLine_s, $count_s);
        $HexLine_s .= $HexCS;
        $HexLine_s .= "\n";
        $$HexString_s .= $HexLine_s;
    }
    return($adrHexLine_s);
}

################################################################################################################
# Function for writing txt files.
# param:  \Content of XML file.
# return: none
################################################################################################################
sub Mem_WriteTxtFiles {
	my ($XMLDescr_s) = @_;
	my $txtFileContent_s = "";
    my $typeOfData_s = ref($XMLDescr_s->{MEM_SECTOR});

    if ($typeOfData_s eq 'ARRAY') {
		foreach my $sector (@{$XMLDescr_s->{MEM_SECTOR}}) {
			$txtFileContent_s = Mem_WriteTxtMarker($sector, "STRING");
			$txtFileContent_s .= Mem_WriteTxtBlock($sector);
			my $file2Write = $sector->{MEM_SECTOR_NUMBER}.".txt";
			print "# Writing txt $file2Write ...\n";
			open (XMLDATA, "> $file2Write") or die "can not open $file2Write";
			print XMLDATA $txtFileContent_s;
			close(XMLDATA);
		}
	}
	else {
		$txtFileContent_s = Mem_WriteTxtMarker($XMLDescr_s->{MEM_SECTOR}, "STRING");
		$txtFileContent_s .= Mem_WriteTxtBlock($XMLDescr_s->{MEM_SECTOR});
		my $file2Write = $XMLDescr_s->{MEM_SECTOR}->{MEM_SECTOR_NUMBER}.".txt";
		print "# Writing txt $file2Write ...\n";
		open (XMLDATA, "> $file2Write") or die "can not open $file2Write";
		print XMLDATA $txtFileContent_s;
		close(XMLDATA);
	}
}

################################################################################################################
# Function for writing eeprom txt files.
# param:  \Content of XML file.
# return: none
################################################################################################################
sub Mem_WriteEepromTxtFiles {
	my ($XMLDescr_s) = @_;
	my $txtFileContent_s = "";
    my $typeOfData_s = ref($XMLDescr_s->{MEM_SECTOR});
    my $sizeEeprom_s;
	
    if ($typeOfData_s eq 'ARRAY') {
		foreach my $sector (@{$XMLDescr_s->{MEM_SECTOR}}) {
			$txtFileContent_s = Mem_WriteEepromTxtMarker($sector, "STRING");
			$sizeEeprom_s = $sector->{MEM_SECTOR_EEPROM_SIZE};
			$txtFileContent_s .= Mem_WriteEepromTxtBlock($sector, $sizeEeprom_s);
			my $file2Write = $sector->{MEM_SECTOR_NUMBER}.".txt";
			print "# Writing txt $file2Write ...\n";
			open (XMLDATA, "> $file2Write") or die "can not open $file2Write";
			print XMLDATA $txtFileContent_s;
			close(XMLDATA);
		}
	}
	else {
		$txtFileContent_s = Mem_WriteEepromTxtMarker($XMLDescr_s->{MEM_SECTOR}, "STRING");
		$sizeEeprom_s = $XMLDescr_s->{MEM_SECTOR}->{MEM_SECTOR_EEPROM_SIZE};
		$txtFileContent_s .= Mem_WriteEepromTxtBlock($XMLDescr_s->{MEM_SECTOR}, $sizeEeprom_s);
		my $file2Write = $XMLDescr_s->{MEM_SECTOR}->{MEM_SECTOR_NUMBER}.".txt";
		print "# Writing txt $file2Write ...\n";
		open (XMLDATA, "> $file2Write") or die "can not open $file2Write";
		print XMLDATA $txtFileContent_s;
		close(XMLDATA);
	}
}

################################################################################################################
# Function for generating info for sector header info for txt files
# param:  \Description of sector
# return: marker info in txt format
################################################################################################################
sub Mem_WriteTxtMarker {
	my ($blockDescr_s, $format_s) = @_;
	my $markerInfo_s = "";
#	$$headerInfo_h->{Status} = "NONE";
#	$$headerInfo_h->{SectorNumber} = $sectorNr_s;
#	$$headerInfo_h->{SectorCounter} = "NOT_DEFINED";
#	$$headerInfo_h->{Erased_Marker} = "NOT_SET";
#FECA01010000C8CC
#	$$headerInfo_h->{Used_Marker} = "NOT_SET";
#FECA02010000C9CC
#	$$headerInfo_h->{Full_Marker} = "NOT_SET";
#	$$headerInfo_h->{Erase_Marker} = "NOT_SET";

	my @erasedMarker_a = ("CA",
						  "FE",
						  "01"
						  ); 
	my @usedMarker_a   = ("CA",
						  "FE",
						  "02"
						 ); 
	my @fullMarker_a   = ("CA",
						  "FE",
						  "03"
						 ); 
	my @eraseMarker_a  = ("CA",
						  "FE",
						  "03"
						 ); 
	my @startMarker_a  = ("CA",
						  "FE",
						  "05"
						 ); 
	my @cloneMarker_a  = ("CA",
						  "FE",
						  "06"
						 ); 
	my @noMarker_a     = (  "$MEM_ERASE_PATTERN",
							"$MEM_ERASE_PATTERN",
							"$MEM_ERASE_PATTERN",
							"$MEM_ERASE_PATTERN",
							"$MEM_ERASE_PATTERN",
							"$MEM_ERASE_PATTERN",
							"$MEM_ERASE_PATTERN",
							"$MEM_ERASE_PATTERN"
						);	
	my @sectorCnt_a;
	my @sectorHeader_a = ();
	
	my $checkSumCalc_s;
	my $startValCS_s;
	
    my $sectorCnt_s = hex($blockDescr_s->{MEM_SECTOR_COUNTER});

	$sectorCnt_a[0] = (($sectorCnt_s & 0xFF0000) >> 16);
	$sectorCnt_a[0] = sprintf("%02X", $sectorCnt_a[0]);

	$sectorCnt_a[1] = (($sectorCnt_s & 0x00FF00) >> 8);
	$sectorCnt_a[1] = sprintf("%02X", $sectorCnt_a[1]);

	$sectorCnt_a[2] = ($sectorCnt_s & 0x0000FF);
	$sectorCnt_a[2] = sprintf("%02X", $sectorCnt_a[2]);

    # if BIG endian mode is requested
    if ($Mem_ControllerDescr{$Mem_ControllerType_s}{Format} eq 'BIGENDIAN') {
        $startValCS_s = 0xCAFE;
	}	
	else {
		$startValCS_s = 0xFECA;
	}		

	if ($blockDescr_s->{MEM_ERASED_MARKER} eq "SET") {
        push @erasedMarker_a, @sectorCnt_a;;
		#$checkSumCalc_s = Mem_CRC16(\@erasedMarker_a, (MEM_SIZE_OF_FEE_MARKER - MEM_SIZE_OF_FEE_CHECKSUM), 0xFECA);
		$checkSumCalc_s = Mem_CRC16(\@erasedMarker_a, (MEM_SIZE_OF_FEE_MARKER - MEM_SIZE_OF_FEE_CHECKSUM), $startValCS_s);
		my $byte_s = sprintf("%02X", ($checkSumCalc_s & 0xFF00) >> 8);
		push @erasedMarker_a, $byte_s;
		my $byte_s = sprintf("%02X", $checkSumCalc_s & 0xFF);
		push @erasedMarker_a, $byte_s;
	}
	else {
		@erasedMarker_a = @noMarker_a;
	}
	push @sectorHeader_a, @erasedMarker_a;
	if ($blockDescr_s->{MEM_USED_MARKER} eq "SET") {
		push @usedMarker_a, @sectorCnt_a;;
		$checkSumCalc_s = Mem_CRC16(\@usedMarker_a, (MEM_SIZE_OF_FEE_MARKER - MEM_SIZE_OF_FEE_CHECKSUM), $startValCS_s);
		my $byte_s = sprintf("%02X", ($checkSumCalc_s & 0xFF00) >> 8);
		push @usedMarker_a, $byte_s;
		my $byte_s = sprintf("%02X", $checkSumCalc_s & 0xFF);
		push @usedMarker_a, $byte_s;
	}
	else {
		@usedMarker_a = @noMarker_a;
	}
	push @sectorHeader_a, @usedMarker_a;

	if ($blockDescr_s->{MEM_FULL_MARKER} eq "SET") {
		push @fullMarker_a, @sectorCnt_a;;
		$checkSumCalc_s = Mem_CRC16(\@fullMarker_a, (MEM_SIZE_OF_FEE_MARKER - MEM_SIZE_OF_FEE_CHECKSUM), $startValCS_s);
		my $byte_s = sprintf("%02X", ($checkSumCalc_s & 0xFF00) >> 8);
		push @fullMarker_a, $byte_s;
		my $byte_s = sprintf("%02X", $checkSumCalc_s & 0xFF);
		push @fullMarker_a, $byte_s;
	}
	else {
		@fullMarker_a = @noMarker_a;
	}
	push @sectorHeader_a, @fullMarker_a;

	if ($blockDescr_s->{MEM_ERASE_MARKER} eq "SET") {
		push @eraseMarker_a, @sectorCnt_a;;
		$checkSumCalc_s = Mem_CRC16(\@eraseMarker_a, (MEM_SIZE_OF_FEE_MARKER - MEM_SIZE_OF_FEE_CHECKSUM), $startValCS_s);
		my $byte_s = sprintf("%02X", ($checkSumCalc_s & 0xFF00) >> 8);
		push @eraseMarker_a, $byte_s;
		my $byte_s = sprintf("%02X", $checkSumCalc_s & 0xFF);
		push @eraseMarker_a, $byte_s;
	}
	else {
		@eraseMarker_a = @noMarker_a;
	}
	push @sectorHeader_a, @eraseMarker_a;
	
	if ($blockDescr_s->{MEM_START_MARKER} eq "SET") {
		push @startMarker_a, @sectorCnt_a;;
		$checkSumCalc_s = Mem_CRC16(\@startMarker_a, (MEM_SIZE_OF_FEE_MARKER - MEM_SIZE_OF_FEE_CHECKSUM), $startValCS_s);
		my $byte_s = sprintf("%02X", ($checkSumCalc_s & 0xFF00) >> 8);
		push @startMarker_a, $byte_s;
		my $byte_s = sprintf("%02X", $checkSumCalc_s & 0xFF);
		push @startMarker_a, $byte_s;
	}
	else {
		@startMarker_a = @noMarker_a;
	}
	push @sectorHeader_a, @startMarker_a;

	if ($blockDescr_s->{MEM_CLONE_MARKER} eq "SET") {
		push @cloneMarker_a, @sectorCnt_a;;
		$checkSumCalc_s = Mem_CRC16(\@cloneMarker_a, (MEM_SIZE_OF_FEE_MARKER - MEM_SIZE_OF_FEE_CHECKSUM), $startValCS_s);
		my $byte_s = sprintf("%02X", ($checkSumCalc_s & 0xFF00) >> 8);
		push @cloneMarker_a, $byte_s;
		my $byte_s = sprintf("%02X", $checkSumCalc_s & 0xFF);
		push @cloneMarker_a, $byte_s;
	}
	else {
		@cloneMarker_a = @noMarker_a;
	}
	push @sectorHeader_a, @cloneMarker_a;

	# Fill the rest of marker section with empty markers
	push @sectorHeader_a, @noMarker_a;
	push @sectorHeader_a, @noMarker_a;
	push @sectorHeader_a, @noMarker_a;
	push @sectorHeader_a, @noMarker_a;
	push @sectorHeader_a, @noMarker_a;
	push @sectorHeader_a, @noMarker_a;

    if ($format_s eq "ARRAY") {
        return (@sectorHeader_a);    
    }

	my $byteCnt_s = 0;
	for my $byte_s (@sectorHeader_a) {
		if ($byteCnt_s >= 8) {
			$markerInfo_s .= "\n";
			$byteCnt_s = 0;
		}
		$byteCnt_s++;
		$markerInfo_s .= $byte_s;	
	}
	$markerInfo_s .= "\n";
	return $markerInfo_s;
}

################################################################################################################
# Function for calculation eep migration header
# param:  \Description of sector
# return: migration marker
################################################################################################################
sub Mem_CalculateEepMigrationMarker {
	my ($blockDescr_s) = @_;
    my $migrationMarker = 0x00;
    my $secLevel = 0;
	my $survival = 0;
    my @Migration_a = ();
	my $tmpVal_s;
    my %ID_h = {};
	
	foreach my $block (@{$blockDescr_s->{MEM_BLOCK}}) {	
	    $tmpVal_s = hex($block->{MEM_BLOCK_ID});
		if (!exists($ID_h{$tmpVal_s})) {
		    $ID_h{$tmpVal_s} = "ist da";
		    push @Migration_a, $tmpVal_s;
	        $tmpVal_s = hex($block->{MEM_BLOCK_FLAGS});
    		if ((hex($block->{MEM_BLOCK_FLAGS}) & 0x01)) {
		        $secLevel = 2;
		    }
		    else {
		        $secLevel = 1;
		    }
			push @Migration_a, $secLevel;
			
			if((hex($block->{EA_RB_SURVIVAL}) eq "TRUE")) {
				$survival = 1;
			}
			else
			{
				$survival = 0;
			}			
		    push @Migration_a, $survival;
		}	
	}	
	my $lenArray_s   = @Migration_a;
	my $startValCS_s = 0xCAFEAFFE;
	
    $migrationMarker = Mem_CRC32(\@Migration_a, $lenArray_s, $startValCS_s);	
	return ($migrationMarker);
}

################################################################################################################
# Function for generating info for sector header info for txt files
# param:  \Description of sector
# return: marker info in txt format
################################################################################################################
sub Mem_WriteEepromTxtMarker {
	my ($blockDescr_s, $format_s) = @_;
	my $markerInfo_s = "";
	my @eepromHeader_a = ();	
	my @eepromHeader4CS_a = ();	
	my $checkSumCalc_s;
	my $startValCS_s;
    my $migrationMarker;
	
# 'MEM_SECTOR_MIGRATION_STARTOFF' => '0x4000',
# 'MEM_SECTOR_MIGRATION_HEADERCS' => '0x7445',
# 'MEM_SECTOR_MIGRATION_ENDADR' => '0xC3010000',
# 'MEM_SECTOR_MIGRATION_MARKER' => '0xF6B4DCF4',
# 'MEM_SECTOR_STATUS' => 'VALID',
# 'MEM_SECTOR_MIGRATION_STARTADR' => '0x0',
# 'MEM_SECTOR_NUMBER' => '0'

	if ($blockDescr_s->{MEM_SECTOR_STATUS} eq 'VALID') {
	    if (hex($blockDescr_s->{MEM_SECTOR_MIGRATION_MARKER}) == 0x00) {
		    # Calculate migration header
    		#0xC57B33D1
            $migrationMarker = Mem_CalculateEepMigrationMarker($blockDescr_s);			

		    $eepromHeader_a[3] = ((($migrationMarker) & 0xFF000000) >> 24);
	    	$eepromHeader_a[2] = ((($migrationMarker) & 0xFF0000) >> 16);
		    $eepromHeader_a[1] = ((($migrationMarker) & 0xFF00) >> 8);
    		$eepromHeader_a[0] = ((($migrationMarker) & 0xFF));

        	$eepromHeader4CS_a[3] = sprintf("%02X", (((($migrationMarker) & 0xFF000000) >> 24)));
	    	$eepromHeader4CS_a[2] = sprintf("%02X", ((($migrationMarker) & 0xFF0000) >> 16));
		    $eepromHeader4CS_a[1] = sprintf("%02X", ((($migrationMarker) & 0xFF00) >> 8));
		    $eepromHeader4CS_a[0] = sprintf("%02X", ((($migrationMarker) & 0xFF)));
		}
		else {
    		$eepromHeader_a[3] = (((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_MARKER}) & 0xFF000000) >> 24));
	    	$eepromHeader_a[2] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_MARKER}) & 0xFF0000) >> 16);
		    $eepromHeader_a[1] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_MARKER}) & 0xFF00) >> 8);
    		$eepromHeader_a[0] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_MARKER}) & 0xFF));

        	$eepromHeader4CS_a[3] = sprintf("%02X", (((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_MARKER}) & 0xFF000000) >> 24)));
		    $eepromHeader4CS_a[2] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_MARKER}) & 0xFF0000) >> 16));
		    $eepromHeader4CS_a[1] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_MARKER}) & 0xFF00) >> 8));
		    $eepromHeader4CS_a[0] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_MARKER}) & 0xFF)));
		}

		$eepromHeader_a[7] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTADR}) & 0xFF000000) >> 24);
		$eepromHeader_a[6] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTADR}) & 0xFF0000) >> 16);
		$eepromHeader_a[5] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTADR}) & 0xFF00) >> 8);
		$eepromHeader_a[4] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTADR}) & 0xFF));

		$eepromHeader_a[11] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_ENDADR}) & 0xFF000000) >> 24);
		$eepromHeader_a[10] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_ENDADR}) & 0xFF0000) >> 16);
		$eepromHeader_a[9]  = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_ENDADR}) & 0xFF00) >> 8);
		$eepromHeader_a[8]  = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_ENDADR}) & 0xFF));

		$eepromHeader_a[13] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTOFF}) & 0xFF00) >> 8);
		$eepromHeader_a[12] = ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTOFF}) & 0xFF));

		$eepromHeader4CS_a[7] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTADR}) & 0xFF000000) >> 24));
		$eepromHeader4CS_a[6] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTADR}) & 0xFF0000) >> 16));
		$eepromHeader4CS_a[5] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTADR}) & 0xFF00) >> 8));
		$eepromHeader4CS_a[4] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTADR}) & 0xFF)));

		$eepromHeader4CS_a[11] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_ENDADR}) & 0xFF000000) >> 24));
		$eepromHeader4CS_a[10] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_ENDADR}) & 0xFF0000) >> 16));
		$eepromHeader4CS_a[9]  = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_ENDADR}) & 0xFF00) >> 8));
		$eepromHeader4CS_a[8]  = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_ENDADR}) & 0xFF)));

		$eepromHeader4CS_a[13] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTOFF}) & 0xFF00) >> 8));
		$eepromHeader4CS_a[12] = sprintf("%02X", ((hex($blockDescr_s->{MEM_SECTOR_MIGRATION_STARTOFF}) & 0xFF)));

	    $startValCS_s = 0xCAFE;
	    $checkSumCalc_s = Mem_CRC16(\@eepromHeader4CS_a, (MEM_SIZE_OF_EEPROM_MIGRATION_HEADER - MEM_SIZE_OF_EEPROM_HEADER_CHECKSUM), $startValCS_s);
		my $byte_s = sprintf("%02X", $checkSumCalc_s & 0xFF);
		push @eepromHeader_a, hex($byte_s);
		my $byte_s = sprintf("%02X", ($checkSumCalc_s & 0xFF00) >> 8);
		push @eepromHeader_a, hex($byte_s);
    	my $byteCnt_s = 0;
	    for my $byte_s (@eepromHeader_a) {
		    if ($byteCnt_s >= 8) {
			    $markerInfo_s .= "\n";
			    $byteCnt_s = 0;
		    }
		    $byteCnt_s++;
		    $markerInfo_s .= sprintf("%02X", $byte_s);	
	    }
    	$markerInfo_s .= "\n";
	}
    # Double the header, redundant storage
	$markerInfo_s .= $markerInfo_s;
    # Fill reserve bytes for eeprom header
	$markerInfo_s .= "0000000000000000\n";
	$markerInfo_s .= "0000000000000000\n";
	$markerInfo_s .= "0000000000000000\n";
	$markerInfo_s .= "0000000000000000\n";
	return $markerInfo_s;
}

#sub Mem_SwapBytes {
#	my ($data_a) = @_;
#	return (my $result_s = @{$data_a}[1] + @{$data_a}[0]);
#}


sub Mem_SwapBytes {
	my ($data_s, $dataLen_s) = @_;
	my $swapData_s = 0;

	if ($dataLen_s == 2) {
        if (uc($EepromUsed_s) eq 'YES') {
		    $swapData_s =  substr($data_s, 2, 2);
		    $swapData_s .=  substr($data_s, 0, 2);
        }
		else {
		    $swapData_s = $data_s;
		}	
	}
	if ($dataLen_s == 4) {
        if (uc($EepromUsed_s) eq 'YES') {
		    $swapData_s =  substr($data_s, 6, 2);
		    $swapData_s .=  substr($data_s, 4, 2);
		    $swapData_s .=  substr($data_s, 2, 2);
		    $swapData_s .=  substr($data_s, 0, 2);
        }
		else {
		    $swapData_s = $data_s;
		}	
	}
	return $swapData_s;
}
	
################################################################################################################
# Function for generating info for blocks for txt files
# param:  \Description of sector
# return: block content in txt format
################################################################################################################
sub Mem_WriteTxtBlock {
	my ($blockDescr_s) = @_;
	my $blockHeaderFeeTmpl_s = "A53C96__BLOCKSTATUS____BLOCKIDX____BLOCKLEN__\n__BLOCKHEADERCRC____BLOCKCRC__";
	my $blockHeader_s;
	my $tmpVal_s;
	my $index_s;	
	my $dataString_s;
	my $txtContent_s = "";
	my $dataString_s;
	my $dataLen_s;
	my $byte_s;
	my $tmp;

#A53C9601E2450070
#CE0D0000E6560101

# Data Block layout:
# Praeambel:  3 Byte 0xA53C96
#A53C96 00 7AA5 0008
#CD9C0000CDB90101
# Status:    1 Byte
# FeeIdx:    2 Byte
# Laenge:    2 Byte
# HeaderCRC: 2 Byte von Praeambel bis Laenge, Startwert Praeambel ?
# BlockCRC:  4 Byte	nur ueber BLockdaten, Startwert HeaderCRC
#                                             'MEM_BLOCK_LEN' => [
#                                             'MEM_BLOCK_FLAGS' => [
#                                             'MEM_BLOCK_NAME' => [
#                                             'MEM_BLOCK_ID' => [
#                                             'MEM_BLOCK_STATUS' => [
#                                             'MEM_BLOCK_CRC' => [
#                                             'MEM_BLOCK_STORAGE' => [
#                                             'MEM_BLOCK_DATA' => [
#                                                                   'MEM_PAGE_DATA' => [
#                                                                                     '0101020304050607'
#                                                      
#typedef struct
#{
#    uint8  Ea_BlockPattern_u8[3];
#    uint8  Ea_BlockFlags_u8;
#    uint16 Ea_BlockNum_u16;
#    uint16 Ea_BlockLen_u16;
#    uint16 Ea_BlockVersion_u16;
#    uint16 Ea_BlockHeader_CS_u16;
#    uint32 Ea_BlockData_CS_u32;
#}Ea_Rb_BlockHeader_tst;                              ]

    my $typeOfData_s = ref($blockDescr_s->{MEM_BLOCK});
    if (($typeOfData_s ne 'ARRAY') && (($typeOfData_s ne ''))){
        my $dummy_h;	
     	my @local_a = ();
		$dummy_h = $blockDescr_s->{MEM_BLOCK};
		push @local_a, $dummy_h;
		push @local_a, $dummy_h;
		$blockDescr_s->{MEM_BLOCK} = \@local_a;
	}

	foreach my $block (@{$blockDescr_s->{MEM_BLOCK}}) {
	    $blockHeader_s = $blockHeaderFeeTmpl_s;
		
	    $tmpVal_s = $block->{MEM_BLOCK_FLAGS};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%02s", $tmpVal_s);
	    $blockHeader_s =~ s/__BLOCKSTATUS__/$tmpVal_s/;

	    $tmpVal_s = $block->{MEM_BLOCK_ID};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%04s", $tmpVal_s);
	    $blockHeader_s =~ s/__BLOCKIDX__/$tmpVal_s/;

	    $tmpVal_s = $block->{MEM_BLOCK_LEN};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%04s", $tmpVal_s);
	    $blockHeader_s =~ s/__BLOCKLEN__/$tmpVal_s/;
	
	    $tmpVal_s = $block->{MEM_BLOCK_HEADER_CRC};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%04s", $tmpVal_s);
	    $blockHeader_s =~ s/__BLOCKHEADERCRC__/$tmpVal_s/;

	    $tmpVal_s = $block->{MEM_BLOCK_CRC};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%08s", $tmpVal_s);
	    $blockHeader_s =~ s/__BLOCKCRC__/$tmpVal_s/;

 		$index_s = 0;
		my $typeOfData_s = ref($block->{MEM_BLOCK_DATA}{MEM_PAGE_DATA});
		if ($typeOfData_s eq 'ARRAY') {
			# Copy the data from array in one string
			$dataString_s = "";
			foreach  (@{$block->{MEM_BLOCK_DATA}{MEM_PAGE_DATA}})  {
				$dataString_s .= $block->{MEM_BLOCK_DATA}{MEM_PAGE_DATA}[$index_s++];
			}
			$dataLen_s = length($dataString_s) / 2;
            
            $blockHeader_s .= substr($dataString_s, 0, 4)."\n";
			for ($tmp=4; $tmp<(($dataLen_s)*2);$tmp+=($MEM_SIZE_OF_FEE_PAGE * 2)) {
    			$blockHeader_s .= substr($dataString_s, $tmp, ($MEM_SIZE_OF_FEE_PAGE * 2))."\n";			
	    	}
		}
		else {
			#	print "Singleblock\n";
			$dataLen_s = hex($block->{MEM_BLOCK_LEN});
			for my $tmp_s (0..(($dataLen_s)*2)-1) {
			#my $s= substr($block->{MEM_BLOCK_DATA}{MEM_PAGE_DATA}, $tmp_s, 1);
				$blockHeader_s .= substr($block->{MEM_BLOCK_DATA}{MEM_PAGE_DATA}, $tmp_s, 1);
				if ($tmp_s == 3) {
					$blockHeader_s .= "\n";
				}		
			}
		}
        # if block has redundant checksum
        if (hex($block->{MEM_BLOCK_FLAGS}) & MEM_BLOCK_STATUS_DOUBLE_CS) {
            $tmpVal_s = $block->{MEM_BLOCK_CRC2};
       	    $tmpVal_s =~ s/0x//;
            $blockHeader_s .= substr($tmpVal_s, 0, 2);
            $blockHeader_s .= substr($tmpVal_s, 2, 2);
            $blockHeader_s .= substr($tmpVal_s, 4, 2);
            $blockHeader_s .= substr($tmpVal_s, 6, 2);
            $dataLen_s += 4;
        }

		if ($blockHeader_s =~ /\n$/) {
			$blockHeader_s =~ s/\n$//;
		}
		
        my $numRestBytes = (($dataLen_s)-2) % $MEM_SIZE_OF_FEE_PAGE;
        if ($numRestBytes == 0) {
            $numRestBytes = $MEM_SIZE_OF_FEE_PAGE;
        }
        
        #print "Rest of bytes: $numRestBytes\n\n";
		for my $fill_s ($numRestBytes..($MEM_SIZE_OF_FEE_PAGE-1)) {
            $blockHeader_s .= $MEM_ERASE_PATTERN;
			
		}
		$blockHeader_s .= "\n";
		$txtContent_s .= $blockHeader_s;
	}
	return $txtContent_s;	
}

################################################################################################################
# Function for generating info for blocks for txt files
# param:  \Description of sector
# return: block content in txt format
################################################################################################################
sub Mem_WriteEepromTxtBlock {
	my ($blockDescr_s, $sizeEeprom_s) = @_;
	my $blockHeaderEepTmpl_s = "AFFE80__BLOCKSTATUS____BLOCKIDX____BLOCKLEN____BLOCKVERSION____BLOCKHEADERCRC____BLOCKCRC__";
	my $blockHeader_s;
	my $tmpVal_s;
	my $index_s;	
	my $dataString_s;
	my $txtContent_s = "";
	my $dataString_s;
	my $dataLen_s;
	my $byte_s;
	my $tmp;
    my $formatString_s = "";
	
#A53C9601E2450070
#CE0D0000E6560101

# Data Block layout:
# Praeambel:  3 Byte 0xA53C96
#A53C96 00 7AA5 0008
#CD9C0000CDB90101
# Status:    1 Byte
# FeeIdx:    2 Byte
# Laenge:    2 Byte
# HeaderCRC: 2 Byte von Praeambel bis Laenge, Startwert Praeambel ?
# BlockCRC:  4 Byte	nur ueber BLockdaten, Startwert HeaderCRC
#                                             'MEM_BLOCK_LEN' => [
#                                             'MEM_BLOCK_FLAGS' => [
#                                             'MEM_BLOCK_NAME' => [
#                                             'MEM_BLOCK_ID' => [
#                                             'MEM_BLOCK_STATUS' => [
#                                             'MEM_BLOCK_CRC' => [
#                                             'MEM_BLOCK_STORAGE' => [
#                                             'MEM_BLOCK_DATA' => [
#                                                                   'MEM_PAGE_DATA' => [
#                                                                                     '0101020304050607'
#                                                      
#typedef struct
#{
#    uint8  Ea_BlockPattern_u8[3];
#    uint8  Ea_BlockFlags_u8;
#    uint16 Ea_BlockNum_u16;
#    uint16 Ea_BlockLen_u16;
#    uint16 Ea_BlockVersion_u16;
#    uint16 Ea_BlockHeader_CS_u16;
#    uint32 Ea_BlockData_CS_u32;
#}Ea_Rb_BlockHeader_tst;                              ]

    my $typeOfData_s = ref($blockDescr_s->{MEM_BLOCK});
    if ($typeOfData_s ne 'ARRAY') {
        my $dummy_h;	
     	my @local_a = ();
		$dummy_h = $blockDescr_s->{MEM_BLOCK};
		push @local_a, $dummy_h;
		push @local_a, $dummy_h;
		$blockDescr_s->{MEM_BLOCK} = \@local_a;
	}

	foreach my $block (@{$blockDescr_s->{MEM_BLOCK}}) {
	    $blockHeader_s = $blockHeaderEepTmpl_s;
		
	    $tmpVal_s = $block->{MEM_BLOCK_FLAGS};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%02s", $tmpVal_s);
	    $blockHeader_s =~ s/__BLOCKSTATUS__/$tmpVal_s/;

	    $tmpVal_s = $block->{MEM_BLOCK_ID};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%04s", $tmpVal_s);
		$tmpVal_s = sprintf("%04s", Mem_SwapBytes($tmpVal_s, 2));
	    $blockHeader_s =~ s/__BLOCKIDX__/$tmpVal_s/;

	    $tmpVal_s = $block->{MEM_BLOCK_LEN};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%04s", $tmpVal_s);
		$tmpVal_s = sprintf("%04s", Mem_SwapBytes($tmpVal_s, 2));
	    $blockHeader_s =~ s/__BLOCKLEN__/$tmpVal_s/;

   	    $tmpVal_s = $block->{MEM_BLOCK_VERSION};
        $tmpVal_s =~ s/0x//;
        $tmpVal_s = sprintf("%04s", $tmpVal_s);
	    $tmpVal_s = sprintf("%04s", Mem_SwapBytes($tmpVal_s, 2));
        $blockHeader_s =~ s/__BLOCKVERSION__/$tmpVal_s/;
		
	    $tmpVal_s = $block->{MEM_BLOCK_HEADER_CRC};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%04s", $tmpVal_s);
		$tmpVal_s = sprintf("%04s", Mem_SwapBytes($tmpVal_s, 4));
	    $blockHeader_s =~ s/__BLOCKHEADERCRC__/$tmpVal_s/;

	    $tmpVal_s = $block->{MEM_BLOCK_CRC};
	    $tmpVal_s =~ s/0x//;
	    $tmpVal_s = sprintf("%08s", $tmpVal_s);
		$tmpVal_s = sprintf("%04s", Mem_SwapBytes($tmpVal_s, 4));
	    $blockHeader_s =~ s/__BLOCKCRC__/$tmpVal_s/;

 		$index_s = 0;
		my $typeOfData_s = ref($block->{MEM_BLOCK_DATA}{MEM_PAGE_DATA});
		if ($typeOfData_s eq 'ARRAY') {
			# Copy the data from array in one string
			$dataString_s = "";
			foreach  (@{$block->{MEM_BLOCK_DATA}{MEM_PAGE_DATA}})  {
				$dataString_s .= $block->{MEM_BLOCK_DATA}{MEM_PAGE_DATA}[$index_s++];
			}
			$dataLen_s = length($dataString_s) / 2;
            
   			for ($tmp=0; $tmp<(($dataLen_s)*2);$tmp+=(MEM_SIZE_OF_EEPROM_PAGE_TXT * 2)) {
    			$blockHeader_s .= substr($dataString_s, $tmp, (MEM_SIZE_OF_EEPROM_PAGE_TXT * 2));			
	    	}
		}
		else {
			$dataLen_s = hex($block->{MEM_BLOCK_LEN});
			for my $tmp_s (0..(($dataLen_s)*2)-1) {
				$blockHeader_s .= substr($block->{MEM_BLOCK_DATA}{MEM_PAGE_DATA}, $tmp_s, 1);
			}
		}
		
        my $numRestBytes = (($dataLen_s)) % MEM_SIZE_OF_EEPROM_PAGE;
        if ($numRestBytes == 0) {
            $numRestBytes = MEM_SIZE_OF_EEPROM_PAGE;
        }
		for my $fill_s ($numRestBytes..(MEM_SIZE_OF_EEPROM_PAGE-1)) {
            $blockHeader_s .= "00";
		}

        my $numRestBytes = (($dataLen_s)) % MEM_SIZE_OF_EEPROM_PAGE_TXT;
        if ($numRestBytes == 0) {
        }
		$txtContent_s .= $blockHeader_s;
	}

	# Fill the rest of eeprom txt page with 0x00
	my $Len_s = length($txtContent_s) / 2;
    my $numRestBytes = $Len_s % MEM_SIZE_OF_EEPROM_PAGE_TXT;
	for my $fill_s ($numRestBytes..(MEM_SIZE_OF_EEPROM_PAGE_TXT-1)) {
        $txtContent_s .= "00";
	}
    
	# Now format the complete string to eeprom txt format (8 bytes per line)
	my $Len_s = length($txtContent_s) / 2;
	for ($tmp=0; $tmp<(($Len_s)*2);$tmp+=(MEM_SIZE_OF_EEPROM_PAGE_TXT * 2)) {
		$formatString_s .= substr($txtContent_s, $tmp, (MEM_SIZE_OF_EEPROM_PAGE_TXT * 2))."\n";			
  	}
	
	# Now fill eeprom dump with 0x00 to size of eeprom type
	my $fillLen_s = $sizeEeprom_s - $Len_s - MEM_SIZE_OF_EEPROM_MARKER_AREA;
	if ($fillLen_s >= 0) {
        for (my $tmp = 0; $tmp < $fillLen_s; $tmp += MEM_SIZE_OF_EEPROM_PAGE_TXT) {
	        $formatString_s .= "0000000000000000\n";
		}	        
	}
	return $formatString_s;	
}

################################################################################################################
# Function for merging hex files.
# param:  \array with list of hex files
# return: none
################################################################################################################
sub Mem_MergeHexFiles {
	my ($arFileList_a , $hexFileName_s) = @_;    
	my $endHexFile_s = ":00000001FF";
	my $line_s;
	my $file;
	open (HEX_OUT, ">$hexFileName_s") || die "Unable to open file ", $hexFileName_s, "\n";
	print @{$arFileList_a};
	
	foreach my $file (@{$arFileList_a}) {
	print "$file\n";
		open (HEX_IN,  $file) || die "Unable to open file ", $file, "\n";
		while (defined($line_s = <HEX_IN>)) {
			if ($line_s =~ /$endHexFile_s/) {
			}
			else {
				print HEX_OUT $line_s;
			}
		}
		close (HEX_IN);
    }
	print HEX_OUT $endHexFile_s;
	close (HEX_OUT);
}


################################################################################################################
# Function for sorting sectors.
# param:  \sector info
# return: none
################################################################################################################
sub Mem_SortSectors {
	my ($SectorInfo_a) = @_;

	my @sortArray_a  = ();
	my @redArray_a   = ();
    my @undefArray_a = ();
	
	# Idee: 
	# Weglassen von Sektoren ohne Counter
	# Sortieren aufsteigend nach Sektorwechsel Counter 
	# Weglassen von Sektoren ohne USED marker nur mit ERASE Marker ?

    #{Erase_Marker}	
	
	# Searching for sectors with no sector counter and delete them
	foreach my $sector_s (@{$SectorInfo_a}) {
		if (($sector_s->{SectorCounter} ne "NOT_DEFINED") && ($sector_s->{Erase_Marker} ne "SET")) {
			push @redArray_a, $sector_s;
		}
	}

	# Sorting along to sector counter
	@sortArray_a = sort {$a->{SectorCounter} <=> $b->{SectorCounter} } @redArray_a;	
	foreach my $sector_s (@{$SectorInfo_a}) {
		if ($sector_s->{Erase_Marker} eq "SET") {
			push @undefArray_a, $sector_s;
		}
	}
	@undefArray_a = sort {$a->{SectorNumber} <=> $b->{SectorNumber} } @undefArray_a;	
	push @sortArray_a, @undefArray_a;
	return (@sortArray_a);
}

################################################################################################################
# Function for reading txt files.
# param:  \block descriptor
# return: none
################################################################################################################
sub Mem_ParsingTxtFiles {
	my ($txtDump_a, $RawData_a, $controllerType_s, $hexFile_s) = @_;
    my @txtArray_a;
	my @sectorInfo_a;
	my @blockInfo_a;
	my $sectorCnt_s = 0;
    my $tmpValue;
    my @rawData_a = ();
    my @dataInfo_a;
    my $dataLen_s;
    my @adSectorStart_a = ();
	my $idxSector_s;
	
   	foreach my $sectorNr (sort keys %{$Mem_ControllerDescr{$controllerType_s}{FlashLayout}}) {
        push @adSectorStart_a, $sectorNr;
	}
	$idxSector_s = @adSectorStart_a;
	
    foreach my $txtFile_s (@{$txtDump_a}) {
        print "# Open text file $txtFile_s ...\n";
        @txtArray_a  = ();		
        # Open txt files
        {
			open (TXTFILE, "<$txtFile_s") ||die("\nERROR:\nThe file $txtFile_s could not be opened or doesn't exist!\n");
			@txtArray_a = <TXTFILE>;
			close(TXTFILE);			
		}
        @rawData_a = ();
		
        foreach my $line (@txtArray_a) {
            my @LocalData = split(//, $line);
            for (my $tmp = 0; $tmp <= 15; $tmp+=2) {
    		    $tmpValue = (join('',$LocalData[$tmp], $LocalData[$tmp+1]));
                push @rawData_a, $tmpValue;
            }
        }

        if ($controllerType_s ne 'EEPROM') {
    		# Check if the length of the txt files fits to controller type
            # Check ony first sector, this does not work if sectors has different size
		    my $len_s = $Mem_ControllerDescr{$Mem_ControllerType_s}{FlashLayout}{SECTOR0}{ENDADR} - $Mem_ControllerDescr{$Mem_ControllerType_s}{FlashLayout}{SECTOR0}{STARTADR} + 1;
            my $lenTxt_s = @rawData_a;
		    if ($lenTxt_s != $len_s) {
			    my $diff_s = $lenTxt_s - $len_s;
			    @rawData_a = @rawData_a[0..$len_s-1];
		    }
            my $lenTxt1_s = @rawData_a;
        }
        my $localData_a = {};               

        # Take address from controller beginning with the latest one
        $localData_a->{SectorStartAdr} = $Mem_ControllerDescr{$controllerType_s}{FlashLayout}{$adSectorStart_a[$idxSector_s-1]}{STARTADR};
		$idxSector_s--;
        #$localData_a->{SectorStartAdr} = 0xCAFEAFFE;
        @{$localData_a->{Data}} = @rawData_a;
        push @{$RawData_a}, \$localData_a;
	}
}

################################################################################################################
# Function for scrambling array with hex data
# param:  \array with hex data
# return: array with hex data
################################################################################################################
sub Mem_ScrambleHex {
    my ($hexArray_s) = @_;
    
    if ($Mem_HexFormast != INTELHEX) {
    return (@{$hexArray_s});    
    }
   return (@{$hexArray_s});        
}
	
################################################################################################################
# Function for reading hex files.
# param:  \array with raw data
# return: none
################################################################################################################
sub Mem_ParsingHexFiles {
	my ($hexDump_a, $RawData_a, $controllerType_s, $hexFile_s) = @_;
	my $startAdr;
	my $endAdr;
	my @hexTmp_a;
    my $data_h;
    my @hexData_a = ();
    my $hexLines_s;

   	foreach my $sectorNr (sort keys %{$Mem_ControllerDescr{$controllerType_s}{FlashLayout}}) {
        $startAdr = $Mem_ControllerDescr{$controllerType_s}{FlashLayout}{$sectorNr}{STARTADR};
		$endAdr = $Mem_ControllerDescr{$controllerType_s}{FlashLayout}{$sectorNr}{ENDADR};
		foreach my $hexTmp (@{$hexDump_a}) {
			printf ("# Searching data for sector %s with address range: %X-%X", $sectorNr, $startAdr, $endAdr);
			print " in hex file $hexTmp ...\n";
			@hexTmp_a = ();
			@hexTmp_a = Hex_ExtractData($hexTmp, $Mem_ControllerDescr{$controllerType_s}{FlashLayout}{$sectorNr}{STARTADR}, $Mem_ControllerDescr{$controllerType_s}{FlashLayout}{$sectorNr}{ENDADR});			
			if (@hexTmp_a) {
                my $localData_a = {};               
                $localData_a->{SectorStartAdr} = $startAdr;
                @{$localData_a->{Data}} = @hexTmp_a;
                push @{$RawData_a}, \$localData_a;
            }
        }
    }
    
#	foreach my $hexTmp (@{$hexDump_a}) {
#		print "# Open hex file $hexTmp and check start address ...\n";
#		open (HEXFILE, "<$hexTmp") ||die("\nERROR:\nThe file $hexTmp could not be opened or doesn't exist!\n");
#		$hexLines_s = <HEXFILE>;
#	    close(HEXFILE);			
#       my $hexStart_s = $hexLines_s;
#      $hexStart_s =~ s/:02000004//;
#        $hexStart_s =~ m/([0-9-A-F]{4})/;
#        $hexStart_s = hex($1."0000");
#        my $hexEnd_s = $hexStart_s + 0x100000;
#	    @hexTmp_a = ();
#		@hexTmp_a = Hex_ExtractData($hexTmp, $hexStart_s, $hexEnd_s);			

#		if (@hexTmp_a) {
#    		my $localData_a = {};
#            $localData_a->{SectorStartAdr} = $hexStart_s;
#            @{$localData_a->{Data}} = @hexTmp_a;
#            push @{$RawData_a}, \$localData_a;
#		}		
#		else {
#			# No data found for requested address range in hex file
#		}
#	}
}

################################################################################################################
# Function for scanning data for a sector.
# param:  \array with block data
# param:  \block info
# return: none
################################################################################################################
sub Mem_ScanBlocks {
	my ($blockData_a, $blockInfo_a, $startAdr_s) = @_;    
    my $byteCnt_s = 0;
    my @blockHeader_a;
    my $blockLen_s;
    my @localblockData_a;
    my $checkSumCalc_s;
    my $checkSumExp_s;
    my $checkSumStart_s;
    my %singleBlock_h;
    my $localBLockInfo_s;
    my $RemainBytes_s = 0;
    my $lenActBlock_s;  
    my $blockOverlap_s;
    my @tmpblockData_a = ();
    my @unUsedBytes_a = ();
    my $FlashAdr_s = $startAdr_s;
    


# Data Block layout:
# Praeambel:  3 Byte 0xA53C96
#A53C96 00 7AA5 0008
#CD9C0000CDB90101
# Status:    1 Byte
# FeeIdx:    2 Byte
# Laenge:    2 Byte
# HeaderCRC: 2 Byte von Praeambel bis Laenge, Startwert Praeambel ?
# BlockCRC:  4 Byte	nur ueber BLockdaten, Startwert HeaderCRC
# Header geht ueber 2 Pages
# Kompletter Header (16 Byte) muss in alten Sektor passen, nicht sektor ueberlappend, Daten koennen fliessend ueber Grenze gehen.

    #printf ("StartAdr: %X\n", $FlashAdr_s);
# use constant MEM_BLOCK_STATUS_INVALIDATED  => 0x08       # Bit 3
# use constant MEM_BLOCK_STATUS_DOUBLE_CS    => 0x20       # Bit 5

    # Get lenth of data array 
    $RemainBytes_s = @{$blockData_a};
    # If there are any rest bytes from other sector        
    if ($BlockOverlap_h->{BlockOverlap} == 1) {
        # Getting bytes from old sector
        @tmpblockData_a = ();
            
        # Get data from old sector
        push @tmpblockData_a, @{$BlockOverlap_h->{BlockData}};

        # Calculate bytes in new sector
        my $RestData_s = $BlockOverlap_h->{BlockLen} - $BlockOverlap_h->{BlockSizeDone};
        @localblockData_a = ();

        # Take data from new sector for this overlap block
        @localblockData_a = @{$blockData_a}[0..($RestData_s-1)];
        push @tmpblockData_a, @localblockData_a;

        $localBLockInfo_s = {};

        if ($BlockOverlap_h->{BlockFlags} & MEM_BLOCK_STATUS_DOUBLE_CS) {
			
			$blockLen_s = $BlockOverlap_h->{BlockLen} - 4;
            $localBLockInfo_s->{BlockDoubleCS} = "YES";
            $localBLockInfo_s->{BlockCRC2} = ((hex($tmpblockData_a[$blockLen_s]) << 24)) | 
                                              (hex($tmpblockData_a[$blockLen_s+1]) << 16) | 
                                              (hex($tmpblockData_a[$blockLen_s+2]) << 8) | 
                                              (hex($tmpblockData_a[$blockLen_s+3]));
        }
        else {
            $localBLockInfo_s->{BlockCRC2} = "None";
    	    $blockLen_s = $BlockOverlap_h->{BlockLen};
        }
		
        $checkSumCalc_s = Mem_CRC32(\@tmpblockData_a, $blockLen_s, $BlockOverlap_h->{BlockHeaderCRC});
        #printf ("CS calc: %X\n", $checkSumCalc_s);
        #printf ("CS exp:%X\n" ,$BlockOverlap_h->{BlockCRC});
        if (($checkSumCalc_s == $BlockOverlap_h->{BlockCRC}) || ($checkSumCalc_s == $localBLockInfo_s->{BlockCRC2})){
            $localBLockInfo_s->{BlockStatus} = "VALID";
            
            # Check if block is invalidated
            if ($singleBlock_h{BlockFlags} & MEM_BLOCK_STATUS_INVALIDATED) {
                $localBLockInfo_s->{BlockStatus} = "INVALIDATED";
                $localBLockInfo_s->{BlockDoubleCS} = "NO";
                $localBLockInfo_s->{BlockCRC2} = "None";
            }
        }
        else {
            $localBLockInfo_s->{BlockStatus} = "IN_VALID";
        }
        $localBLockInfo_s->{BlockID} = $BlockOverlap_h->{BlockId};
        $localBLockInfo_s->{BlockName} = "UNKNOWN";
        $localBLockInfo_s->{BlockStorage} = "Emulation";
        $localBLockInfo_s->{BlockVersion} = 0;
        $localBLockInfo_s->{BlockFlags} = $BlockOverlap_h->{BlockFlags};
        $localBLockInfo_s->{BlockCRC} = $BlockOverlap_h->{BlockCRC};
        $localBLockInfo_s->{BlockHeaderCRC} = $BlockOverlap_h->{BlockHeaderCRC};
        $localBLockInfo_s->{BlockLen} = $BlockOverlap_h->{BlockLen};
        push @{$localBLockInfo_s->{BlockData}}, @tmpblockData_a;

        # if block was valid or invalidated, then push to global block info
        if (($localBLockInfo_s->{BlockStatus} eq "VALID") || ($localBLockInfo_s->{BlockStatus} eq "INVALIDATED")) {        
            push @{$blockInfo_a}, $localBLockInfo_s;
        }    
        else {
            $localBLockInfo_s = {};
        }
        $BlockOverlap_h->{BlockOverlap} = 0;
        
        my @restArray_a = ();

        # Align rest bytes on flash page size
        if ($RestData_s % $MEM_SIZE_OF_FEE_PAGE != 0) {
            $RestData_s += ($MEM_SIZE_OF_FEE_PAGE - ($RestData_s % $MEM_SIZE_OF_FEE_PAGE));
        }
        # Remove rest bytes from data array
        # if block was valid, then remove data of block from data buffer
        if (($localBLockInfo_s->{BlockStatus} eq "VALID") || ($localBLockInfo_s->{BlockStatus} eq "INVALIDATED")) {        
            @restArray_a = @{$blockData_a}[$RestData_s..$RemainBytes_s-1];
            @{$blockData_a} = @restArray_a;
            $RemainBytes_s -= $RestData_s;
        }
        #printf ("FlashAdr vor: %X\n", $FlashAdr_s);
        #printf ("RestData: %X\n", $RestData_s);
        $FlashAdr_s += $RestData_s;
        #printf ("FlashAdr nach: %X\n", $FlashAdr_s);
    }  

    foreach my $byte (@{$blockData_a}) {
        # Take out block header info from data array
        @blockHeader_a = @{$blockData_a}[$byteCnt_s..$byteCnt_s+MEM_BLOCK_HEADER_SIZE-1];   
        #print "BLock:\n@blockHeader_a \n";
        $byteCnt_s += MEM_BLOCK_HEADER_SIZE;
        
        if (Mem_CheckBlockHeader(\@blockHeader_a, \%singleBlock_h)) {
            $FlashAdr_s = $byteCnt_s + $startAdr_s - MEM_BLOCK_HEADER_SIZE;

            # Reset local block buffer
            $localBLockInfo_s = {};
            
            # If there are some unused bytes before
            if (@unUsedBytes_a) {
                #print @unUsedBytes_a;
                my $size_s = @unUsedBytes_a;
                $localBLockInfo_s->{BlockID} = '0x00';
                $localBLockInfo_s->{BlockName} = "RAW_DATA";
                $localBLockInfo_s->{BlockStatus} = "IN_VALID";
                $localBLockInfo_s->{BlockStorage} = "Emulation";
                $localBLockInfo_s->{BlockVersion} = 0;
                $localBLockInfo_s->{BlockFlags} = '0x00';
                $localBLockInfo_s->{BlockCRC} = '0x0000';
                $localBLockInfo_s->{BlockCRC2} = 'None';
                $localBLockInfo_s->{BlockHeaderCRC} = '0x000';
                #$localBLockInfo_s->{BlockLen} = $size_s;
                $localBLockInfo_s->{BlockLen} = 0;
                push @{$localBLockInfo_s->{BlockData}}, @unUsedBytes_a;
                push @{$blockInfo_a}, $localBLockInfo_s;
                @unUsedBytes_a = ();
                # Reset local block buffer
                $localBLockInfo_s = {};
            }
                       
            # if block length is greater than data in array, seems this block overlaps from one sector to another            
            if (($byteCnt_s + $singleBlock_h{BlockLen}) > $RemainBytes_s) {
                #print "Nicht genug Bytes\n";
                #print "Len of block: $singleBlock_h{BlockLen} Byte Count: $byteCnt_s Gesamt: $RemainBytes_s\n";
                #print "BlockId: $singleBlock_h{BlockIdx}\n";
                $lenActBlock_s = $RemainBytes_s - $byteCnt_s;
                $BlockOverlap_h->{BlockOverlap} = 1;
                $BlockOverlap_h->{BlockSizeOverlap} = $singleBlock_h{BlockLen};
                $BlockOverlap_h->{BlockSizeDone} = $lenActBlock_s;
                $BlockOverlap_h->{BlockLen} = $singleBlock_h{BlockLen};
                $BlockOverlap_h->{BlockFlags} = $singleBlock_h{BlockFlags};
                $BlockOverlap_h->{BlockId} = $singleBlock_h{BlockIdx};
                $BlockOverlap_h->{BlockCRC} = $singleBlock_h{BlockCRC};
                $BlockOverlap_h->{BlockCRC2} = "None";
                $BlockOverlap_h->{BlockHeaderCRC} = $singleBlock_h{BlockHeaderCRC};
                if ($singleBlock_h{BlockFlags} & MEM_BLOCK_STATUS_DOUBLE_CS) {
                    $BlockOverlap_h->{BlockDoubleCS} = "YES";
                }
				else {
                    $BlockOverlap_h->{BlockDoubleCS} = "NO";
                    $BlockOverlap_h->{BlockCRC2} = "None";
				}
			}
            else {
                # Take original length of block
                $lenActBlock_s = $singleBlock_h{BlockLen};
            }
            
            @localblockData_a = ();
            @localblockData_a = @{$blockData_a}[$byteCnt_s..($byteCnt_s+$lenActBlock_s-1)];
            
            # if block overlap store data buffer
            if ($BlockOverlap_h->{BlockOverlap} == 1) {
                $BlockOverlap_h->{BlockData} = \@localblockData_a;
            }
            
			if ($singleBlock_h{BlockFlags} & MEM_BLOCK_STATUS_DOUBLE_CS) {
			    $blockLen_s = $singleBlock_h{BlockLen} - 4;
			}
			else {
			    $blockLen_s = $singleBlock_h{BlockLen};
			}
            $checkSumCalc_s = Mem_CRC32(\@localblockData_a, $blockLen_s, $singleBlock_h{BlockHeaderCRC});

            if ($singleBlock_h{BlockFlags} & MEM_BLOCK_STATUS_DOUBLE_CS) {
                $localBLockInfo_s->{BlockDoubleCS} = "YES";
                $localBLockInfo_s->{BlockCRC2} = ((hex($localblockData_a[$blockLen_s]) << 24)) | 
                                                 (hex($localblockData_a[$blockLen_s+1]) << 16) | 
                                                 (hex($localblockData_a[$blockLen_s+2]) << 8) | 
                                                 (hex($localblockData_a[$blockLen_s+3]));
            }
            else {
                $localBLockInfo_s->{BlockCRC2} = "None";
            }

            #printf ("CS calc: %X\n", $checkSumCalc_s);
            #printf ("CS exp:%X\n" ,$singleBlock_h{BlockCRC});
            #printf ("CS2 exp:%X\n" ,$localBLockInfo_s->{BlockCRC2});
            if (($checkSumCalc_s == $singleBlock_h{BlockCRC}) || ($checkSumCalc_s == $localBLockInfo_s->{BlockCRC2})){
                $localBLockInfo_s->{BlockStatus} = "VALID";
                # Check if block is invalidated
                if ($singleBlock_h{BlockFlags} & MEM_BLOCK_STATUS_INVALIDATED) {
                    $localBLockInfo_s->{BlockStatus} = "INVALIDATED";
                    $localBLockInfo_s->{BlockDoubleCS} = "NO";
                    $localBLockInfo_s->{BlockCRC2} = "None";
                }
            }
            else {
                if ($BlockOverlap_h->{BlockOverlap} == 0) {
                    $localBLockInfo_s->{BlockStatus} = "IN_VALID";
                    my $id_s = Dez2Hex($singleBlock_h{BlockIdx});
                    Mem_Log("Block Header with id  $id_s is valid, but block checksum is not correct, try to find the nex block ...", 0);
                    print "Blockheader:\n";
                    print @blockHeader_a;
                    print "\n\nBlockdata:\n";
                    print @localblockData_a;
                    printf ("\nCS calc: %X\n", $checkSumCalc_s);
                    printf ("CS exp : %X\n" ,$singleBlock_h{BlockCRC});
                }
            }
                       
            #print "Block ok with block idx $singleBlock_h{BlockIdx}\n";
            $byteCnt_s += $singleBlock_h{BlockLen};
            # if the block has double checksum increment by 4
            if ($localBLockInfo_s->{BlockDoubleCS} eq "YES") {
                #$byteCnt_s += 4;
            }
            $localBLockInfo_s->{BlockID} = $singleBlock_h{BlockIdx};
            $localBLockInfo_s->{BlockName} = "UNKNOWN";
            $localBLockInfo_s->{BlockStorage} = "Emulation";
            $localBLockInfo_s->{BlockVersion} = 0;
            $localBLockInfo_s->{BlockFlags} = $singleBlock_h{BlockFlags};
            $localBLockInfo_s->{BlockCRC} = $singleBlock_h{BlockCRC};
            $localBLockInfo_s->{BlockHeaderCRC} = $singleBlock_h{BlockHeaderCRC};
            $localBLockInfo_s->{BlockLen} = $singleBlock_h{BlockLen};
            $localBLockInfo_s->{FlashAdr} = $FlashAdr_s;  

            # Increment flash address
            #$FlashAdr_s += MEM_BLOCK_HEADER_SIZE;
            #$FlashAdr_s += $singleBlock_h{BlockLen};

            if ($BlockOverlap_h->{BlockOverlap} == 1) {
                $localBLockInfo_s->{BlockOverlap} = "YES";
            }

     		push @{$localBLockInfo_s->{BlockData}}, @localblockData_a;

            # Correct for flash page alignement
            if ($byteCnt_s % $MEM_SIZE_OF_FEE_PAGE != 0) {
                # Correct flash address
                $FlashAdr_s += ($MEM_SIZE_OF_FEE_PAGE - ($byteCnt_s % $MEM_SIZE_OF_FEE_PAGE));
                $byteCnt_s += ($MEM_SIZE_OF_FEE_PAGE - ($byteCnt_s % $MEM_SIZE_OF_FEE_PAGE));
            }
            push @{$blockInfo_a}, $localBLockInfo_s;
        }
        else {
            #Mem_Log ("Block Header is not valid, seems any problem ... ", 0);
            # Decrement data array with size of header
            $byteCnt_s -= MEM_BLOCK_HEADER_SIZE;
            # Try to find next header on next flash page
            $byteCnt_s += $MEM_SIZE_OF_FEE_PAGE;
            # Correct flash address
            ##$FlashAdr_s -= MEM_BLOCK_HEADER_SIZE;
            ##$FlashAdr_s += $MEM_SIZE_OF_FEE_PAGE;
            #print "Unbenutzt:\n@blockHeader_a\n";
            push @unUsedBytes_a, @blockHeader_a;
        }
    }
    #print "Ungenutzt: @unUsedBytes_a\n";exit;
}

################################################################################################################
# Function for scanning data for a sector.
# param:  \array with block data
# param:  \block info
# return: none
################################################################################################################
sub Mem_CheckBlockHeader {
    my ($blockData_a, $blockInfo_h) = @_;
    my $blockStatus_s = 0;
    my $checkSumCalc_s;
    my $checkSumExp_s;
	my $block_status_s;

#     /*  typedef struct
#        {
#            uint8   Praeambel[3];
#            uint8   Status;
#            uint16  FeeIndex;
#            uint16  BlkLength;
#            uint16  HdrCrc16;
#            uint8   BlkCrc32[4];
#        }Fee_BlkHeader_t;

# A53C96 00 7AA5 0008
# CD9C 0000CDB9 0101
# A53C96 00 A12B 002C CD6D0000D06900000000A01FA01FA01FA01F000000000000A2

    if ((hex(@{$blockData_a}[0]) == 0xA5) && (hex(@{$blockData_a}[1]) == 0x3C) && (hex(@{$blockData_a}[2]) == 0x96)) {
	    
		$block_status_s=(hex@{$blockData_a}[3]);
		$checkSumCalc_s = Mem_CRC16(\@{$blockData_a}, 8, MEM_FEE_MARKER_PATTERN);
		$checkSumExp_s = ((hex(@{$blockData_a}[8]) << 8)) | (hex(@{$blockData_a}[9]));
        #printf ("CS calc: %X\n", $checkSumCalc_s);
        #printf ("CS exp:%X\n" ,$checkSumExp_s);
		if ($checkSumCalc_s == $checkSumExp_s) {
		
		      
               $blockStatus_s = 1;
               $blockInfo_h->{BlockLen} = ((hex(@{$blockData_a}[6]) << 8)) | (hex(@{$blockData_a}[7]));        
               $blockInfo_h->{BlockIdx} = ((hex(@{$blockData_a}[4]) << 8)) | (hex(@{$blockData_a}[5]));        
               $blockInfo_h->{BlockFlags} = hex(@{$blockData_a}[3]);        
               $blockInfo_h->{BlockHeaderCRC} = $checkSumExp_s;        
               #$blockInfo_h->{BlockCRC} = ((hex(@{$blockData_a}[12]) << 8)) | (hex(@{$blockData_a}[13]));
               $blockInfo_h->{BlockCRC} = ((hex(@{$blockData_a}[10]) << 24)) | (hex(@{$blockData_a}[11]) << 16) | (hex(@{$blockData_a}[12]) << 8) | (hex(@{$blockData_a}[13]));
			    if(($block_status_s & MEM_BLOCK_STATUS_IGNOREBIT)){
			       
				 # printf ("Bit7is set: Mem_CheckBlockHeader 1 \n");
				 $blockStatus_s =1 ;
			   }
           }
		
		#else
		#{
		
		    #nsajithp : thomas comment to modify this behaviour. and print the data
		    #$blockStatus_s=1;
			#printf ("BlockStatus read to check Bit7 : %X\n", $block_status_s);
			#$block_index_s= ((hex(@{$blockData_a}[4]) << 8)) | (hex(@{$blockData_a}[5]));
			#printf ("Block index :%X\n", $block_index_s); 
			
		    #do nothing 
		#}
    }
    return $blockStatus_s;    
}

################################################################################################################
# Function for detecting marker.
# param:  \array with sector header data
# param:  \sector info
# return: none
################################################################################################################
sub Mem_DetectMarker {
	my ($headerData_a, $headerInfo_h, $sectorNr_s) = @_;    
	my $cntMarker_s;
	my @markerData_a;
	my $checkSumCalc_s;
	my $checkSumExp_s;
	my $markerPattern_s;
	my $markerID_s;
	my $SectorCnt_s;
	my $startValCS_s;
	$cntMarker_s = 0;

#typedef struct
#{
#    uint16  xPattern;           /* static marker pattern: 0xCAFE */
#    uint8   xIdent;             /* ident to identify the marker: 0x01 Erased-Marker, 0x02 Used-Marker, 0x03 Full-Marker, 0x04 Erase-Request */
#    uint8   xContent[3];
#    uint16  xChecksum;          /* crc16 checksum, calculation over Patter, Ident and content */
#}Fee_MarkerProp_t;
	
	$$headerInfo_h->{Status} = "NONE";
	$$headerInfo_h->{SectorNumber} = $sectorNr_s;
	$$headerInfo_h->{SectorCounter} = "NOT_DEFINED";
	$$headerInfo_h->{Erased_Marker} = "NOT_SET";
	$$headerInfo_h->{Used_Marker} = "NOT_SET";
	$$headerInfo_h->{Full_Marker} = "NOT_SET";
	$$headerInfo_h->{Erase_Marker} = "NOT_SET";
	$$headerInfo_h->{Start_Marker} = "NOT_SET";
	$$headerInfo_h->{Clone_Marker} = "NOT_SET";
	for ($cntMarker_s = 0; $cntMarker_s < @{$headerData_a}; $cntMarker_s += MEM_SIZE_OF_FEE_MARKER) {
		@markerData_a = @{$headerData_a}[$cntMarker_s..(MEM_SIZE_OF_FEE_MARKER-1+$cntMarker_s)];

        # if BIG endian mode is requested
        if ($Mem_ControllerDescr{$Mem_ControllerType_s}{Format} eq 'BIGENDIAN') {
			$startValCS_s = 0xCAFE;
		}	
		else {
			$startValCS_s = 0xFECA;
		}		

		$checkSumCalc_s = Mem_CRC16(\@markerData_a, (MEM_SIZE_OF_FEE_MARKER - MEM_SIZE_OF_FEE_CHECKSUM), $startValCS_s);
		my $checkSumExp_s = ((hex($markerData_a[MEM_SIZE_OF_FEE_MARKER-2]) << 8)) | (hex($markerData_a[MEM_SIZE_OF_FEE_MARKER-1]));
        #printf ("Exp CS: %X\n", $checkSumExp_s);
        #printf ("Calc CS: %X\n", $checkSumCalc_s);
        if ($checkSumExp_s == $checkSumCalc_s) {
        $markerPattern_s = ((hex($markerData_a[0]) << 8)) | (hex($markerData_a[1]));
        if ($markerPattern_s == MEM_FEE_MARKER_PATTERN) {
				$markerID_s = hex($markerData_a[2]);
				$SectorCnt_s = (((hex($markerData_a[3]) << 16) | (hex($markerData_a[4]) << 8) | (hex($markerData_a[5]))));
				if ($markerID_s == MEM_FEE_ERASED_MARKER) {
					$$headerInfo_h->{Erased_Marker} = "SET";
					$$headerInfo_h->{Status} = "ERASED";
					$$headerInfo_h->{SectorCounter} = $SectorCnt_s;
				}
				if ($markerID_s == MEM_FEE_USED_MARKER) {
					$$headerInfo_h->{Used_Marker} = "SET";
					$$headerInfo_h->{Status} = "ACTIVE";
					$$headerInfo_h->{SectorCounter} = $SectorCnt_s;
				}
				if ($markerID_s == MEM_FEE_FULL_MARKER) {
					$$headerInfo_h->{Full_Marker} = "SET";
					$$headerInfo_h->{Status} = "FULL";
					$$headerInfo_h->{SectorCounter} = $SectorCnt_s;
				}
				if ($markerID_s == MEM_FEE_ERASE_MARKER) {
					$$headerInfo_h->{Erase_Marker} = "SET";
					$$headerInfo_h->{Status} = "ERASE";
				}
				if ($markerID_s == MEM_FEE_START_MARKER) {
					$$headerInfo_h->{Start_Marker} = "SET";
					$$headerInfo_h->{OffsetStartAdr} = $SectorCnt_s;
				}
				if ($markerID_s == MEM_FEE_CLONE_MARKER) {
					$$headerInfo_h->{Clone_Marker} = "SET";
				}
			}
		}	
	}
}


################################################################################################################
# Function to calculating checksum.
# param:  \data array
# param:  length of data
# param:  start value for checksum.
# return: checksum value
################################################################################################################
sub Mem_CRC16 {
	my ($data_a, $len_s, $startVal_s) = @_;
	my $checkSum_s;
	my $cnt_s;
	my $tmpData_s;
	
    if (uc($Mem_Checksum_s) eq "ADD") {
        $checkSum_s = $startVal_s;
        for ($cnt_s = 0; $cnt_s < $len_s; $cnt_s++) {
            $tmpData_s = $$data_a[$cnt_s];
            $checkSum_s += hex($tmpData_s) & 0xFFFF;
        }
        return ($checkSum_s & 0xFFFF);
    }
    if (uc($Mem_Checksum_s) eq "CRC") {
        my @CRC16CCITTTAB =
        (
            0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
            0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
            0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6,
            0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de,
            0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485,
            0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d,
            0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4,
            0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc,
            0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823,
            0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b,
            0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12,
            0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a,
            0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41,
            0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49,
            0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70,
            0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78,
            0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f,
            0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067,
            0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e,
            0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256,
            0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d,
            0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
            0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c,
            0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634,
            0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab,
            0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3,
            0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a,
            0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92,
            0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9,
            0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1,
            0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8,
            0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0
        );


        my $index_s;
        my $CRC_16_H1021_TABLEMASK  = 0xFF;
        my $CRC_16_H1021_JUNKREST   = 8;
        my $CRC_16_H1021_JUNK       = 8;
        my $CrcTemp_s = $startVal_s;
       
        for ($index_s = 0; $index_s < $len_s; ++$index_s) {
            my $data_s = hex($$data_a[$index_s]);
            $CrcTemp_s ^= ($data_s << $CRC_16_H1021_JUNKREST);
            $CrcTemp_s = ($CrcTemp_s << $CRC_16_H1021_JUNK) ^ $CRC16CCITTTAB[($CrcTemp_s >> $CRC_16_H1021_JUNKREST) & $CRC_16_H1021_TABLEMASK];
        }
    return($CrcTemp_s & 0xFFFF);  
    }    
}

################################################################################################################
# Function to calculating checksum.
# param:  \data array
# param:  length of data
# param:  start value for checksum.
# return: checksum value
################################################################################################################
sub Mem_CRC32 {
	my ($data_a, $len_s, $startVal_s) = @_;
	my $checkSum_s;
	my $cnt_s;
	my $tmpData_s;
	
    if (uc($Mem_Checksum_s) eq "ADD") {
        $checkSum_s = $startVal_s;
        for ($cnt_s = 0; $cnt_s < $len_s; $cnt_s++) {
            $tmpData_s = $$data_a[$cnt_s];
            $checkSum_s += hex($tmpData_s) & 0xFFFFFFFF;
        }
        return ($checkSum_s & 0xFFFFFFFF);
    }
    if (uc($Mem_Checksum_s) eq "CRC") {
        my @CRC32CCITTTAB =
        (
            0x00000000, 0x77073096, 0xee0e612c, 0x990951ba,
            0x076dc419, 0x706af48f, 0xe963a535, 0x9e6495a3,
            0x0edb8832, 0x79dcb8a4, 0xe0d5e91e, 0x97d2d988,
            0x09b64c2b, 0x7eb17cbd, 0xe7b82d07, 0x90bf1d91,
            0x1db71064, 0x6ab020f2, 0xf3b97148, 0x84be41de,
            0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7,
            0x136c9856, 0x646ba8c0, 0xfd62f97a, 0x8a65c9ec,
            0x14015c4f, 0x63066cd9, 0xfa0f3d63, 0x8d080df5,
            0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
            0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b,
            0x35b5a8fa, 0x42b2986c, 0xdbbbc9d6, 0xacbcf940,
            0x32d86ce3, 0x45df5c75, 0xdcd60dcf, 0xabd13d59,
            0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116,
            0x21b4f4b5, 0x56b3c423, 0xcfba9599, 0xb8bda50f,
            0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924,
            0x2f6f7c87, 0x58684c11, 0xc1611dab, 0xb6662d3d,
            0x76dc4190, 0x01db7106, 0x98d220bc, 0xefd5102a,
            0x71b18589, 0x06b6b51f, 0x9fbfe4a5, 0xe8b8d433,
            0x7807c9a2, 0x0f00f934, 0x9609a88e, 0xe10e9818,
            0x7f6a0dbb, 0x086d3d2d, 0x91646c97, 0xe6635c01,
            0x6b6b51f4, 0x1c6c6162, 0x856530d8, 0xf262004e,
            0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457,
            0x65b0d9c6, 0x12b7e950, 0x8bbeb8ea, 0xfcb9887c,
            0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65,
            0x4db26158, 0x3ab551ce, 0xa3bc0074, 0xd4bb30e2,
            0x4adfa541, 0x3dd895d7, 0xa4d1c46d, 0xd3d6f4fb,
            0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
            0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9,
            0x5005713c, 0x270241aa, 0xbe0b1010, 0xc90c2086,
            0x5768b525, 0x206f85b3, 0xb966d409, 0xce61e49f,
            0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4,
            0x59b33d17, 0x2eb40d81, 0xb7bd5c3b, 0xc0ba6cad,
            0xedb88320, 0x9abfb3b6, 0x03b6e20c, 0x74b1d29a,
            0xead54739, 0x9dd277af, 0x04db2615, 0x73dc1683,
            0xe3630b12, 0x94643b84, 0x0d6d6a3e, 0x7a6a5aa8,
            0xe40ecf0b, 0x9309ff9d, 0x0a00ae27, 0x7d079eb1,
            0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe,
            0xf762575d, 0x806567cb, 0x196c3671, 0x6e6b06e7,
            0xfed41b76, 0x89d32be0, 0x10da7a5a, 0x67dd4acc,
            0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5,
            0xd6d6a3e8, 0xa1d1937e, 0x38d8c2c4, 0x4fdff252,
            0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b,
            0xd80d2bda, 0xaf0a1b4c, 0x36034af6, 0x41047a60,
            0xdf60efc3, 0xa867df55, 0x316e8eef, 0x4669be79,
            0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
            0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f,
            0xc5ba3bbe, 0xb2bd0b28, 0x2bb45a92, 0x5cb36a04,
            0xc2d7ffa7, 0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d,
            0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x026d930a,
            0x9c0906a9, 0xeb0e363f, 0x72076785, 0x05005713,
            0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0x0cb61b38,
            0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7, 0x0bdbdf21,
            0x86d3d2d4, 0xf1d4e242, 0x68ddb3f8, 0x1fda836e,
            0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
            0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c,
            0x8f659eff, 0xf862ae69, 0x616bffd3, 0x166ccf45,
            0xa00ae278, 0xd70dd2ee, 0x4e048354, 0x3903b3c2,
            0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db,
            0xaed16a4a, 0xd9d65adc, 0x40df0b66, 0x37d83bf0,
            0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9,
            0xbdbdf21c, 0xcabac28a, 0x53b39330, 0x24b4a3a6,
            0xbad03605, 0xcdd70693, 0x54de5729, 0x23d967bf,
            0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
            0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d
        );
     
        my $index_s;
        my $CRC_32_REVH04C11DB7_TABLEMASK = 0xFF;
        my $CRC_32_REVH04C11DB7_JUNK      = 8;

        my $CrcTemp_s = $startVal_s;
        for ($index_s = 0; $index_s < $len_s; ++$index_s) {
            my $tmpData_s = hex($$data_a[$index_s]);
            $CrcTemp_s ^= $tmpData_s;
            $CrcTemp_s = ($CrcTemp_s >> $CRC_32_REVH04C11DB7_JUNK) ^ $CRC32CCITTTAB[$CrcTemp_s & $CRC_32_REVH04C11DB7_TABLEMASK];
        }
        $CrcTemp_s ^= 0xFFFFFFFF;
        return($CrcTemp_s);
    }    

}

################################################################################################################
# Function to create XML file with sector description.
# param:  \block descriptor
# return: none
################################################################################################################
sub Mem_CompressData {
	my ($sectorDescr, $report_s, $useHistory) = @_;    
    my $foundBlockIDs_h;
	$report_s .= "BlockOverview.txt";
	if ($useHistory == 1) {
		return;
	}
	else {
	    foreach my $tmp (@{$sectorDescr}) {
            foreach my $tmpBlock (@{$tmp->{Blocks}}) {
			    my $blockId = Dez2Hex($tmpBlock->{BlockID});
		        $foundBlockIDs_h->{$blockId}{ID} = "Found";
		        $foundBlockIDs_h->{$blockId}{Name} = $tmpBlock->{BlockName};
		        $foundBlockIDs_h->{$blockId}{Data} = $tmpBlock->{BlockData};
		        $foundBlockIDs_h->{$blockId}{Warning} = $tmpBlock->{Warning};
		    }	
		}
    }		

	open (REPORT, "> $report_s") or die "can not open $report_s";
    print  "# Writing block overview $report_s ...\n";
	foreach my $tmp (sort keys %{$foundBlockIDs_h}) {
        print REPORT "\n\n------------------------------------------------------------------------------------------------------------------------";
		print REPORT "\n", $foundBlockIDs_h->{$tmp}{Warning};
		print REPORT "\n\nId: $tmp    Name: $foundBlockIDs_h->{$tmp}{Name}";
		print REPORT "\nData: ";
        foreach my $byte_s (@{$foundBlockIDs_h->{$tmp}{Data}}) {
       	    print REPORT $byte_s;
	    }
	}	
	close(REPORT);
}

################################################################################################################
# Function to create XML file with sector description.
# param:  \block descriptor
# return: none
################################################################################################################
sub Mem_MergeConfigData {
	my ($sectorDescr, $configDescr) = @_;    
    my $blockname_s;
	my $blocklen_s;

   	foreach my $tmp (@{$sectorDescr}) {
        foreach my $tmpBlock (@{$tmp->{Blocks}}) {
            Mem_GetBlockData($tmpBlock->{BlockID}, $configDescr, \$blockname_s, \$blocklen_s);
            if ($blockname_s ne "NOT_FOUND") {
                $tmpBlock->{BlockName} = $blockname_s;
                

				if (($blocklen_s != $tmpBlock->{BlockLen}) && ($tmpBlock->{BlockStatus} ne "INVALIDATED")) {
				    $tmpBlock->{Warning} = "Pers. id has changed, block length does not match";
				}
            }
        }
    }
}

################################################################################################################
# Function for getting the block name.
# param:  block id
# param:  \xml config descriptor
# return: block name
################################################################################################################
sub Mem_GetBlockData {
    my ($blockId_s, $configDescr, $blockname_s, $blocklen_s) = @_;
    my $idToCompare_s;
    
    $$blockname_s = "NOT_FOUND";
	
    if (uc($EepromUsed_s) ne 'YES') {
        foreach my $block (@{$$configDescr->{FEE_BLOCKDESCRIPTOR}{FEE_BLOCK_PROP}}) {
   	    
		    if ($block->{FEE_RB_PERSISTENT_ID} =~ /0x|0X/) {
		        $idToCompare_s = hex($block->{FEE_RB_PERSISTENT_ID});
		    }
		    else {
		        $idToCompare_s = $block->{FEE_RB_PERSISTENT_ID};
		    }	
		    if ($blockId_s == $idToCompare_s) {
                $$blockname_s = $block->{FEE_BLOCK_SHORT_NAME};
				$$blocklen_s = $block->{FEE_BLOCK_SIZE};
            }
        }
	}
    else {
        foreach my $block (@{$$configDescr->{EA_BLOCKDESCRIPTOR}{EA_BLOCK_PROP}}) {
   	    
		    if ($block->{FEE_RB_PERSISTENT_ID} =~ /0x|0X/) {
		        $idToCompare_s = hex($block->{EA_RB_PERSISTENT_ID});
		    }
		    else {
		        $idToCompare_s = $block->{EA_RB_PERSISTENT_ID};
		    }	
		    if ($blockId_s == $idToCompare_s) {
                $$blockname_s = $block->{EA_BLOCK_SHORT_NAME};
				$$blocklen_s = $block->{EA_BLOCK_SIZE};
            }
        }
    }	
}

################################################################################################################
# Function for parsing config XML file from make.
# param:  \block descriptor
# return: none
################################################################################################################
sub Mem_ParseXmlConfig {
	my ($configuration_s, $configFile_s) = @_;    
    my $Conf_s;
    $$configuration_s = Mem_ReadXMLFile($configFile_s);
}


################################################################################################################
# Function to create XML file with sector description.
# param:  \block descriptor
# return: none
################################################################################################################
sub Mem_CreateDataXml {
# <MEM_DATA>
#   <MEM_SECTOR>
#       <MEM_SECTOR_NUMBER> 0 </MEM_SECTOR_NUMBER>
#     	<MEM_SECTOR_STATUS> active </MEM_SECTOR_STATUS>
#       <MEM_ERASED_MARKER> valid </MEM_ERASED_MARKER>
#       <MEM_USED_MARKER> valid </MEM_USED_MARKER>
#       <MEM_FULL_MARKER> valid </MEM_FULL_MARKER>
#       <MEM_ERASE_MARKER> valid </MEM_ERASE_MARKER>
#       <MEM_BLOCK_DATA>
#         <MEM_BLOCK_ID> 0 </MEM_BLOCK_ID>
#         <MEM_BLOCK_NAME> Block0 </MEM_BLOCK_NAME>
#         <MEM_BLOCK_STATUS> valid </MEM_BLOCK_STATUS>
#         <MEM_BLOCK_FLAGS> 0x00 </MEM_BLOCK_FLAGS>
#         <MEM_BLOCK_STORAGE> Emulation </MEM_BLOCK_STORAGE>
#         <MEM_BLOCK_LEN> 32 </MEM_BLOCK_LEN>
#         <MEM_BLOCK_CRC> 0x1234 </MEM_BLOCK_CRC>
#         <MEM_BLOCK_DATA> 1234 </MEM_BLOCK_DATA>
#       </MEM_BLOCK_DATA>
#   </MEM_SECTOR>
# </MEM_DATA>

	my ($sectorDescr, $DataXml) = @_;    
	my $sectorTmplFee = <<SECTORTEMPLATE;
     <MEM_SECTOR_NUMBER>__SECTORNUMBER__</MEM_SECTOR_NUMBER>
     <MEM_SECTOR_STATUS>__SECTORSTATUS__</MEM_SECTOR_STATUS>
     <MEM_SECTOR_STARTADR>__SECTORSTARTADR__</MEM_SECTOR_STARTADR>
     <MEM_SECTOR_COUNTER>__SECTORCOUNTER__</MEM_SECTOR_COUNTER>
     <MEM_ERASED_MARKER>__SECTORMARKER1__</MEM_ERASED_MARKER>
     <MEM_USED_MARKER>__SECTORMARKER2__</MEM_USED_MARKER>
     <MEM_FULL_MARKER>__SECTORMARKER3__</MEM_FULL_MARKER>
     <MEM_ERASE_MARKER>__SECTORMARKER4__</MEM_ERASE_MARKER>
     <MEM_START_MARKER>__SECTORMARKER5__</MEM_START_MARKER>
     <MEM_START_OFFSET>__SECTOROFFSET__</MEM_START_OFFSET>
     <MEM_CLONE_MARKER>__SECTORMARKER6__</MEM_CLONE_MARKER>
SECTORTEMPLATE

	my $sectorTmplEep = <<SECTORTEMPLATE;
     <MEM_SECTOR_NUMBER>__SECTORNUMBER__</MEM_SECTOR_NUMBER>
     <MEM_SECTOR_STATUS>__SECTORSTATUS__</MEM_SECTOR_STATUS>
     <MEM_SECTOR_MIGRATION_MARKER>__MIGRATIONMARKER__</MEM_SECTOR_MIGRATION_MARKER>
     <MEM_SECTOR_MIGRATION_STARTADR>__MIGRATIONSTARTADR__</MEM_SECTOR_MIGRATION_STARTADR>
     <MEM_SECTOR_MIGRATION_ENDADR>__MIGRATIONENDADR__</MEM_SECTOR_MIGRATION_ENDADR>
     <MEM_SECTOR_MIGRATION_STARTOFF>__MIGRATIONSTARTOFF__</MEM_SECTOR_MIGRATION_STARTOFF>
     <MEM_SECTOR_MIGRATION_HEADERCS>__MIGRATIONHEADERCS__</MEM_SECTOR_MIGRATION_HEADERCS>
     <MEM_SECTOR_EEPROM_SIZE>__EEPROM_SIZE__</MEM_SECTOR_EEPROM_SIZE>
SECTORTEMPLATE

	my $blockTmpl = <<BLOCKTEMPLATE;	
       <MEM_BLOCK>
         <MEM_BLOCK_ID>__BLOCKID__</MEM_BLOCK_ID>
         <MEM_BLOCK_NAME>__BLOCKNAME__</MEM_BLOCK_NAME>
         <MEM_BLOCK_STATUS>__BLOCKSTATUS__</MEM_BLOCK_STATUS>
         <MEM_BLOCK_FLAGS>__BLOCKFLAGS__</MEM_BLOCK_FLAGS>
         <MEM_BLOCK_STORAGE>__BLOCKSTORAGE__</MEM_BLOCK_STORAGE>
         <MEM_BLOCK_LEN>__BLOCKLEN__</MEM_BLOCK_LEN>
         <MEM_BLOCK_VERSION>__BLOCKVERSION__</MEM_BLOCK_VERSION>
         <MEM_BLOCK_HEADER_CRC>__BLOCKHEADERCRC__</MEM_BLOCK_HEADER_CRC>
         <MEM_BLOCK_CRC>__BLOCKCRC__</MEM_BLOCK_CRC>
         <MEM_BLOCK_CRC2>__BLOCKCRC2__</MEM_BLOCK_CRC2>
         <MEM_BLOCK_DATA> 
__BLOCKDATA__         </MEM_BLOCK_DATA>
       </MEM_BLOCK>
BLOCKTEMPLATE

    my $pageDataTmpl = <<PAGEDATATEMPLATE;
           <MEM_PAGE_DATA>__PAGADATA__</MEM_PAGE_DATA> 
PAGEDATATEMPLATE

    my $XMLFile = "<MEM_DATA>\n";
    my $sector;
    my $block;
    my $page = "";
    my $pageCnt;
    my $tmpData;
    my $val_s;

	foreach my $tmp (@{$sectorDescr}) {
        $sector = "  <MEM_SECTOR>\n";
		if ($EepromUsed_s ne 'YES') {	
		    $sector .= $sectorTmplFee;
		    $sector =~ s/\_\_SECTORNUMBER\_\_/$tmp->{SectorNumber}/;        
		    $sector =~ s/\_\_SECTORSTATUS\_\_/$tmp->{Status}/;        
            $val_s = Dez2Hex($tmp->{SectorStartAdr});
		    $sector =~ s/\_\_SECTORSTARTADR\_\_/$val_s/;        
            $val_s = Dez2Hex($tmp->{SectorCounter});
		    $sector =~ s/\_\_SECTORCOUNTER\_\_/$val_s/;        
		    $sector =~ s/\_\_SECTORMARKER1\_\_/$tmp->{Erased_Marker}/;        
		    $sector =~ s/\_\_SECTORMARKER2\_\_/$tmp->{Used_Marker}/;        
		    $sector =~ s/\_\_SECTORMARKER3\_\_/$tmp->{Full_Marker}/;        
		    $sector =~ s/\_\_SECTORMARKER4\_\_/$tmp->{Erase_Marker}/;        
		    $sector =~ s/\_\_SECTORMARKER5\_\_/$tmp->{Start_Marker}/;        
            $val_s = Dez2Hex($tmp->{OffsetStartAdr});
			#print $val_s;exit;
		    $sector =~ s/\_\_SECTOROFFSET\_\_/$val_s/;        
		    $sector =~ s/\_\_SECTORMARKER6\_\_/$tmp->{Clone_Marker}/;        
		}
        else {
		    $sector .= $sectorTmplEep;
		    $sector =~ s/\_\_SECTORNUMBER\_\_/$tmp->{SectorNumber}/;        
		    $sector =~ s/\_\_SECTORSTATUS\_\_/$tmp->{Status}/;        
		    $sector =~ s/\_\_MIGRATIONMARKER\_\_/$tmp->{MigrationMarker}/;        
		    $sector =~ s/\_\_MIGRATIONSTARTADR\_\_/$tmp->{MigrationStartAdr}/;        
		    $sector =~ s/\_\_MIGRATIONENDADR\_\_/$tmp->{MigrationEndAdr}/;        
		    $sector =~ s/\_\_MIGRATIONSTARTOFF\_\_/$tmp->{MigrationStartOff}/;        
		    $sector =~ s/\_\_MIGRATIONHEADERCS\_\_/$tmp->{MigrationHeaderCS}/;        
		    $sector =~ s/\_\_EEPROM_SIZE\_\_/$tmp->{EepromSize}/;        
        }		
        $XMLFile .= $sector;	
        foreach my $tmpBlock (@{$tmp->{Blocks}}) {
            $block = $blockTmpl;
            my $val = Dez2Hex($tmpBlock->{BlockID});
            $block =~ s/__BLOCKID__/$val/;
            $block =~ s/__BLOCKNAME__/$tmpBlock->{BlockName}/;
            $block =~ s/__BLOCKSTATUS__/$tmpBlock->{BlockStatus}/;
            $val = Dez2Hex($tmpBlock->{BlockFlags});
            $block =~ s/__BLOCKFLAGS__/$val/;
            $block =~ s/__BLOCKSTORAGE__/$tmpBlock->{BlockStorage}/;
            my $val = Dez2Hex($tmpBlock->{BlockLen});
            $block =~ s/__BLOCKLEN__/$val/;
            my $val = Dez2Hex($tmpBlock->{BlockVersion});
            $block =~ s/__BLOCKVERSION__/$val/;
            my $val = Dez2Hex($tmpBlock->{BlockHeaderCRC});
            $block =~ s/__BLOCKHEADERCRC__/$val/;
            my $val = Dez2Hex($tmpBlock->{BlockCRC});
            $block =~ s/__BLOCKCRC__/$val/;
            if ($tmpBlock->{BlockCRC2} eq "None") {
                my $val = $tmpBlock->{BlockCRC2};
                $block =~ s/__BLOCKCRC2__/$val/;
            }
            else {
                my $val = Dez2Hex($tmpBlock->{BlockCRC2});
                $block =~ s/__BLOCKCRC2__/$val/;
            }
            # Calculate number of bytes of block data
            #print Dumper(\$tmpBlock->{BlockData});
            my $len = @{$tmpBlock->{BlockData}};
            $page = "";
            $pageCnt = 0;
            $tmpData = "";
            for my $tmp (0 .. $len-1) {
                $tmpData .= @{$tmpBlock->{BlockData}}[$tmp];
                $pageCnt++;
                if ($pageCnt >= $MEM_SIZE_OF_FEE_PAGE) {
                    $page .= $pageDataTmpl;
                    $page =~ s/__PAGADATA__/$tmpData/;
                    $tmpData = "";
                    $pageCnt = 0;
                }    
            }
			# Still some remaining bytes
            if ($pageCnt > 0) {
                $page .= $pageDataTmpl;
                $page =~ s/__PAGADATA__/$tmpData/;
            }
            $block =~ s/__BLOCKDATA__/$page/;           
            $XMLFile .= $block;	      
        }
        $XMLFile .= "  </MEM_SECTOR>\n";
    }
    $XMLFile .= "</MEM_DATA>";
    
    print "# Writing xml file $DataXml with layout information ...\n";
	open (XMLDATA, "> $DataXml") or die "can not open $DataXml";
	print XMLDATA $XMLFile;
	close(XMLDATA);
    #print $XMLFile;
}

################################################################################################################
# Function to create test data without hex file.
# param:  \block descriptor
# return: none
################################################################################################################
sub Mem_CreateTestData {
    my ($SectorInfo_a) = @_;
    my $sectorInfo;
	my $blockInfo;
	my @data_a;

    for my $idx (10 ..29) {
        push @data_a, $idx;
    }
	$sectorInfo = {};
	$sectorInfo->{Status}  = "ACTIVE";
	$sectorInfo->{SectorNumber} = 0;
	$sectorInfo->{SectorCounter} = "NOT_DEFINED";
	$sectorInfo->{Erased_Marker} = "SET";
	$sectorInfo->{Used_Marker} = "SET";
	$sectorInfo->{Full_Marker} = "SET";
	$sectorInfo->{Erase_Marker} = "SET";
	for my $tmp (0 .. 2) {
		$blockInfo = ();		
		$blockInfo->{BlockID}      = $tmp;
		$blockInfo->{BlockName}    = "UNKNOWN";
		$blockInfo->{BlockStatus}  = "VALID";
		$blockInfo->{BlockStorage} = "Emulation";
		$blockInfo->{BlockCRC}     = 0x1234;
		$blockInfo->{BlockLen}     = 32;
		$blockInfo->{BlockData}    = \@data_a;
		push @{$sectorInfo->{Blocks}}, $blockInfo;
	}
	push @{$SectorInfo_a}, $sectorInfo;

		for my $sector_s (1.. 3) {    
		$sectorInfo = {};
		$sectorInfo->{Status}  = "ACTIVE";
		$sectorInfo->{SectorNumber} = $sector_s;
		$sectorInfo->{SectorCounter} = 3-$sector_s;
		$sectorInfo->{Erased_Marker} = "SET";
		$sectorInfo->{Used_Marker} = "SET";
		$sectorInfo->{Full_Marker} = "SET";
		$sectorInfo->{Erase_Marker} = "SET";
   		for my $tmp (0 .. 19) {
			$blockInfo = ();		
			$blockInfo->{BlockID}      = $tmp;
			$blockInfo->{BlockName}    = "UNKNOWN";
			$blockInfo->{BlockStatus}  = "VALID";
			$blockInfo->{BlockFlags}   = 0x00;
			$blockInfo->{BlockStorage} = "Emulation";
			$blockInfo->{BlockCRC}     = 0x1234;
			$blockInfo->{BlockLen}     = 32;
			$blockInfo->{BlockData}    = \@data_a;
			push @{$sectorInfo->{Blocks}}, $blockInfo;
		}
		push @{$SectorInfo_a}, $sectorInfo;
	}
}

# **********************************************************************************************************************
# * U N T E R F U N K T I O N E N
# **********************************************************************************************************************

sub show_bosch_symbol
{
    my $result = "

                    +-------------------------------------------------------+
                    |                                                       |
                    |    **     **                             **     **    |
                    |   * *     * *     CUBAS - MEM-Tool      * *     * *   |
                    |  *  *******  *      ".SCRIPT_NAME."        *  *******  *  |
                    |  *  *     *  *                         *  *     *  *  |
                    |  *  *******  *     Dumpy analysis      *  *******  *  |
                    |   * *     * *                           * *     * *   |
                    |    **     **                             **     **    |
                    |                                                       |
                    +-------------------------------------------------------+
                    | version ".SCRIPT_VERSION."                             CDG-SMT/ESA1 |
                    +-------------------------------------------------------+


";
    return $result;
}


sub numerisch {$a <=> $b};

################################################################################################################
# Dez2Hex: Convert dez to hex.
# param:  dez
# return: hex
################################################################################################################
sub Dez2Hex {
    my $dez = $_[0];
    return sprintf("0x%X",$dez);
}

################################################################################################################
# Hex_GetBaseAdr: Getting segment address of a hex file
# param:  hex line
# return: segement address of hex line
################################################################################################################
sub Hex_GetBaseAdr
 {
    my $string = $_[0];
    my $hex;
    $string =~ s/$Hex_Base_Adr//;
    $hex = hex((substr($string, 0, 4))."0000");
    return sprintf("%X",$hex);
}

################################################################################################################
# Hex_GetOffsetAdr: Getting loffset address of a hex line
# param:  hex line
# param:  hex line length
# return: offset address of hex line
################################################################################################################
sub Hex_GetOffsetAdr
 {
    my $string = $_[0];
    my $LineLen = $_[1];
    my $hex;
    $string =~ s/:$LineLen//;
    $hex = hex(substr($string, 0, 4));
    return sprintf("%X",$hex);
}

################################################################################################################
# Hex_GetDataLen: Getting length of a hex line
# param:  hex line
# return: hex line length
################################################################################################################
sub Hex_GetDataLen
 {
    my $string = $_[0];
    my $len;
    $string =~ s/://;
    $len = hex(substr($string, 0, 2));
    return sprintf("%X", $len);
}

################################################################################################################
# Hex_ExtractData: Extract hex data from a hex file
# param:  hex file
# param:  start address
# param:  end address
# return: hex data
################################################################################################################
sub Hex_ExtractData {
    my $HexFile  = $_[0];
    my $StartAdr = $_[1];
    my $EndAdr   = $_[2];
    my $Hex_Seg_Adr = 0x0;
    my $Hex_Off_Adr = 0x0;
    my $Hex_LineLen = 0x0;
    my $Hex_Address = 0x0;
    my @LocalData = ();
    my @Data = ();
    my $TmpAdr;
    my $Test;
    my $HexLine = "";
    my $DataLine_s;
	
    $/ = "\n";
    open (HEXFILE, "$HexFile" ) or die "can not open file $HexFile";
    while ($HexLine = <HEXFILE>) {
        chomp($HexLine);
        $DataLine_s = 1;
        # If this is a segment offset
        if ($HexLine =~ /$Hex_Base_Adr/) {
            $Hex_Seg_Adr = hex(Hex_GetBaseAdr($HexLine));
            $DataLine_s = 0;
        }
        if ($HexLine =~ /$Hex_EndLine/) {
            $DataLine_s = 0;
        }
        if ($HexLine =~ /$Hex_Data([^:0])/) {
            @LocalData = ();
            $Hex_LineLen = (Hex_GetDataLen($HexLine));
            $Hex_Off_Adr = hex(Hex_GetOffsetAdr($HexLine, $Hex_LineLen));
        }
        $Hex_Address = ($Hex_Seg_Adr + $Hex_Off_Adr);
        #$TmpAdr = (($Hex_Address + hex($Hex_LineLen) - 1));
        $TmpAdr = (($Hex_Address + hex($Hex_LineLen)));
        # Get complete actual address of hex line
        # Check if this address is in requested range
#        my $adr = Dez2Hex($Hex_Address);        
 #       my $adr2 = Dez2Hex($EndAdr);        
  #      my $adr3 = Dez2Hex($TmpAdr);        
   #     print "HexLineAdr: $adr EndAdr: $adr2 Temp: $adr3\n";
        if ($DataLine_s == 1) {
            if (($Hex_Address >= $StartAdr) && ($Hex_Address <= $EndAdr)) {
                # if the complete line fits into address area
                #if ($TmpAdr <= $EndAdr) {
                if ($TmpAdr <= $EndAdr+1) {
    	            @LocalData = (); 
                    Hex_FillData($HexLine, $Hex_LineLen, \@LocalData, 0);
                    push @Data, @LocalData;
                }
                else {
                    @LocalData = ();
                    Hex_FillData($HexLine, Dez2Hex($EndAdr - $Hex_Address), \@LocalData, 0);
                    push @Data, @LocalData;
                }
            }
            else {
                if (($StartAdr >= $Hex_Address)  && ($StartAdr <= $TmpAdr)) {
                    @LocalData = ();
                    Hex_FillData($HexLine,
                                 Dez2Hex($TmpAdr - $StartAdr),
                                 \@LocalData,
                                 (($StartAdr-$Hex_Address)*2));
                    push @Data, @LocalData;
                }
            }
        }
    }
    close (HEXFILE);
    return (@Data);
}


################################################################################################################
# Hex_FillData: fills data in given array.
# param:  hex line
# param:  len of data to fill
# param:  arry in which data should be written
# param:  offset in hex line
# return: none
################################################################################################################
sub Hex_FillData {
    my $string = $_[0];
    my $len    = $_[1];
    my $array  = $_[2];
    my $offset = $_[3];
    my $data;
    my $value1;
    my $value2;
    my $value3;
    my $value4;
    my @LocalData = ();
    my $ct;
    my $bytecnt = 0;
    my @value = ();
    my $tmpvalue;
    my $valuecmpl;

    if (INTELHEX == 1) {
        $string =~ s/://;
        $data = substr($string, (8 + $offset), ((hex($len)*2)));
        @LocalData = split(//, $data);

        for ($ct=0; $ct < (hex($len)*2); $ct+=2) {
		    $tmpvalue = (join('',$LocalData[$ct], $LocalData[$ct+1]));
            $value[$bytecnt] = $tmpvalue;
            if ($bytecnt < 4) {
                $bytecnt++;
            }
            else {
			push @$array, @value;			
                @value = ();
                $bytecnt = 0;
            }
        }
    }
    else {
   	    $string =~ s/://;
        $data = substr($string, (8 + $offset), ((hex($len)*2)));
        @LocalData = split(//, $data);

        for ($ct=0; $ct < (hex($len)*2); $ct+=2) {
            $valuecmpl = (join('',$LocalData[$ct], $LocalData[$ct+1]));
            push @$array, $valuecmpl;
        }
    }
}


sub Mem_ReadXMLFile {
    my ($XmlFile) = @_;
    my $XmlContent_s;

    open (XMLFILE, "$XmlFile" ) or die "can not open file $XmlFile";
    $XmlContent_s = do { local $/; <XMLFILE> };
    close(XMLFILE);

    $XmlContent_s =~ s/\n//g;
    $XmlContent_s =~ s/<!--.*?-->//g;

	# create object
	my $xml = new XML::Simple;

	# read XML file
	print "# Reading XML file $XmlFile ...\n";
#	my $XMLData_s = $xml->XMLin($XmlFile);
    my $XMLData_s = $xml->XMLin($XmlContent_s);
	return $XMLData_s;
}

sub Mem_Log {
	my ($text_s, $abort) = @_;
	print "\n\n# $text_s\n\n";
	if ($abort) {
		exit;
	}	
}



####################################################################################################
# Function for creating details
#
# \return  none
# \retval  none
####################################################################################################
sub Mem_GenerateReportDetails {
	my ($sectorDescr, $ConfigDetailXml, $reportFile_s) = @_;    
    my $localBlk;
    my @blockDetails_s;
    
     my $InfoHeader_s =  <<HEADERINFO;	
+ --------------------------------------------------------------------------------------------------------------+
|                                                                                                               |
|  T H E   M E M - T O O L S   A R E   F O R   R O B E R T   B O S C H   I N T E R N A L   U S E   O N L Y !!!  |
|                                                                                                               |
+---------------------------------------------------------------------------------------------------------------+
HEADERINFO

   my $reportDetailed_s = $InfoHeader_s."\n\n\n\n";
   my $byteOffset;
   my $byteCount;
   my $oldBlkName_s = 1;
   my $blkVersion = 0;

   # Loop over all blocks which could be found in hex file data
	foreach my $tmp (@{$sectorDescr}) {
        foreach my $tmpBlock (@{$tmp->{Blocks}}) {
            # if for this block the name is known
            if ($tmpBlock->{BlockName} ne 'UNKNOWN') {
                # Now search this block in the report details config xml file
                foreach my $block (@{$$ConfigDetailXml->{EEP_BLOCK}}) {
                    # if the block could be found
                    if ($tmpBlock->{BlockName} eq $block->{EEP_BLOCK_NAME})                           {
                        # Now get all data elements for this block  
                        my $typeOfData_s = ref($block->{EEP_BLOCK_CONTENT}{EEP_ELEMENT});
					    if ($typeOfData_s eq 'ARRAY') {
                            foreach my $data (@{$block->{EEP_BLOCK_CONTENT}{EEP_ELEMENT}}) {
                                $localBlk = {};
                                $localBlk->{BLOCK_NAME} = $block->{EEP_BLOCK_NAME};
                                $localBlk->{ELEMENT_NAME} = $data->{EEP_BLOCK_ELEMENT_NAME};
                                $localBlk->{DATATYPE} = $data->{EEP_BLOCK_ELEMENT_TYPE};
                                $localBlk->{LENGTH} = $data->{EEP_BLOCK_ELEMENT_SIZE};
                                $localBlk->{OFFSET} = $data->{EEP_BLOCK_ELEMENT_OFFSET};
                                $localBlk->{VERSION} = $blkVersion;
                                # Now adding data to this block
                                $localBlk->{DATA} = \@{$tmpBlock->{BlockData}};
                                push @blockDetails_s, $localBlk;
                            }
                            $blkVersion++;
						}
                        else {
                            $localBlk = {};
                            my $data = $block->{EEP_BLOCK_CONTENT}{EEP_ELEMENT};
							$localBlk->{BLOCK_NAME} = $block->{EEP_BLOCK_NAME};
                            $localBlk->{ELEMENT_NAME} = $data->{EEP_BLOCK_ELEMENT_NAME};
                            $localBlk->{DATATYPE} = $data->{EEP_BLOCK_ELEMENT_TYPE};
                            $localBlk->{LENGTH} = $data->{EEP_BLOCK_ELEMENT_SIZE};
                            $localBlk->{OFFSET} = $data->{EEP_BLOCK_ELEMENT_OFFSET};
                            $localBlk->{VERSION} = $blkVersion;
                            # Now adding data to this block
                            $localBlk->{DATA} = \@{$tmpBlock->{BlockData}};
                            push @blockDetails_s, $localBlk;
                            $blkVersion++;
                        }						
                   }
                }
            }
        }
    } 
	
	#@blockDetails_s = sort {$a->{BLOCK_NAME} <=> $b->{BLOCK_NAME} } @blockDetails_s;	
    #print Dumper(@blockDetails_s);exit;
    foreach my $block (@blockDetails_s) {          
        $byteCount = $block->{LENGTH};
        $byteOffset = $block->{OFFSET};
        #print "\nBlock: $block->{ELEMENT_NAME}\n";
        #print "\nOffset: $byteOffset\n";
        #print "\nAnzahl: $byteCount\n";
        my @data = @{$block->{DATA}}[$byteOffset..$byteOffset+$byteCount-1];
        my @ConvertData_a = Mem_ConvertData($block->{DATATYPE}, $block->{LENGTH}, \@data);
        $block->{DATA_ELEMENT_RAW} = \@data;
        $block->{DATA_ELEMENT_CONV} = \@ConvertData_a;
        if ($oldBlkName_s != $block->{VERSION}) {
            $reportDetailed_s .= "\n+-----------------------------------+-----------------------------------------+-----------------------+------------+\n";
        }
        else {
            $reportDetailed_s .= "\n";
        }
        $oldBlkName_s = $block->{VERSION};
        $reportDetailed_s .= sprintf "| Block:  %25s | Element: %30s | Type: %15s | Len: %5s | Data(Hex): ", $block->{BLOCK_NAME}, 
                                                                                                             $block->{ELEMENT_NAME},
                                                                                                             $block->{DATATYPE},
                                                                                                             $block->{LENGTH};
        foreach my $byte (@ConvertData_a) {
            $reportDetailed_s .= $byte;
        }
    }
    $reportDetailed_s .= "\n+-----------------------------------+-----------------------------------------+-----------------------+------------+\n";
    
    #print Dumper(@blockDetails_s);
    print "# Writing detailed report file $reportFile_s with detailed content information ...\n";
	open (REPORT, "> $reportFile_s") or die "can not open $reportFile_s";
	print REPORT $reportDetailed_s;
	close(REPORT);
}

####################################################################################################
# Function for converting data in data array
#
# \return  array with converted data, depending on endianess
# \retval  none
####################################################################################################
sub Mem_ConvertData {
	my ($dataType_s, $Len, $data_a) = @_;    
    my @convertData_a = ();
    my $index = 0;
    my $numBytes;

    $numBytes = @{$data_a};

    if ($dataType_s =~ /(uint8|sint8)/) {
        foreach my $byte (@{$data_a}) {
            #print "\nuint8 ...\n";
            push @convertData_a, $byte;
        }
    }

    if ($dataType_s =~ /(uint16|sint16)$/) {
        #print "\nuint16 ...\n";
        for ($index = 0; $index < $numBytes; $index+=2) {
            if ($Mem_ControllerDescr{$Mem_ControllerType_s}{Format} eq 'BIGENDIAN') {
                $convertData_a[$index] = $$data_a[$index];
                $convertData_a[$index+1] = $$data_a[$index+1];
            }
            else {
                $convertData_a[$index+1] = $$data_a[$index];
                $convertData_a[$index] = $$data_a[$index+1];
            }
        }
    }

    if ($dataType_s =~ /(uint32|sint32)/) {
        #print "\nuint32 ...\n";
        for ($index = 0; $index < $numBytes; $index+=4) {
            if ($Mem_ControllerDescr{$Mem_ControllerType_s}{Format} eq 'BIGENDIAN') {
                $convertData_a[$index] = $$data_a[$index];
                $convertData_a[$index+1] = $$data_a[$index+1];
                $convertData_a[$index+2] = $$data_a[$index+2];
                $convertData_a[$index+3] = $$data_a[$index+3];
            }
            else {
                $convertData_a[$index+2]   = $$data_a[$index+1];
                $convertData_a[$index+3] = $$data_a[$index];
                $convertData_a[$index] = $$data_a[$index+3];
                $convertData_a[$index+1] = $$data_a[$index+2];
            }
        }
    }

    if ($dataType_s =~ /(uint64|sint64)/) {
        #print "\nuint64 ...\n";
        for ($index = 0; $index < $numBytes; $index+=8) {
            if ($Mem_ControllerDescr{$Mem_ControllerType_s}{Format} eq 'BIGENDIAN') {
                $convertData_a[$index] = $$data_a[$index];
                $convertData_a[$index+1] = $$data_a[$index+1];
                $convertData_a[$index+2] = $$data_a[$index+2];
                $convertData_a[$index+3] = $$data_a[$index+3];
                $convertData_a[$index+4] = $$data_a[$index+4];
                $convertData_a[$index+5] = $$data_a[$index+5];
                $convertData_a[$index+6] = $$data_a[$index+6];
                $convertData_a[$index+7] = $$data_a[$index+7];
            }
            else {
                $convertData_a[$index]   = $$data_a[$index+1];
                $convertData_a[$index+1] = $$data_a[$index];
                $convertData_a[$index+2] = $$data_a[$index+3];
                $convertData_a[$index+3] = $$data_a[$index+2];
                $convertData_a[$index+4]   = $$data_a[$index+5];
                $convertData_a[$index+5] = $$data_a[$index+4];
                $convertData_a[$index+6] = $$data_a[$index+7];
                $convertData_a[$index+7] = $$data_a[$index+6];
            }
        }
    }
    return @convertData_a;
}

####################################################################################################
# Function adding hex data to global array @HexData
#
# \return  none
# \retval  none
####################################################################################################
sub Mem_AddHexData {
     my $Value = $_[0];
     my $Size = $_[1];
     my $HexData_Local = {};

     $HexData_Local->{VALUE} = $Value;
     $HexData_Local->{SIZE} = $Size;
     push @HexData, $HexData_Local;
}

###################################################################################################
# Function scrambling hex data, input is unscrambled hex data
#
# \return  $ScrambleValue: scrambled hex value
# \retval  none
####################################################################################################
sub SrcambleHexData{
    my $Value = $_[0];
    my $Size = $_[1];
    my $ScrambleValue = "";
    my @DataArray;
    my @ByteArray;
    my $ByteCnt;
    my @Byte;
    my $NibbleCnt = 0;
    my $Tmp;
    my $NullString = "";

    @DataArray = split(//,$Value);
    $NibbleCnt = @DataArray;
    for ($Tmp = $NibbleCnt; $Tmp < ($Size*2); $Tmp++) {
        $NullString .= "0";
    }
    $Value = $NullString.$Value;
    @DataArray = split(//,$Value);

    for ($ByteCnt = 0; $ByteCnt < $Size; $ByteCnt++) {
        $ByteArray[$ByteCnt] = join('',$DataArray[($ByteCnt*2)].$DataArray[($ByteCnt*2)+1]);
    }
    for ($ByteCnt = ($Size-1); $ByteCnt >= 0; $ByteCnt--) {
        $ScrambleValue .= $ByteArray[$ByteCnt];
    }
    return $ScrambleValue;
}

####################################################################################################
# Function calculating checksum of hex line, input is hex line with data
#
# \return  $CSSum: checksum
# \retval  none
####################################################################################################
sub HexCalculateCS {
    my $HexData    = $_[0];
    my $HexLineLen = $_[1];
    my @Data = ();
    my $Sum = 0;
    my $CSSum = 0;
    my $Tmp;
	

    @Data = split(//, $HexData);
    for ($Tmp = 1; $Tmp < (($HexLineLen+4)*2); $Tmp+=2) {
        $Sum = join('',$Data[$Tmp], $Data[$Tmp+1]);
        $CSSum = hex($Sum) + $CSSum;

    }
    $Sum = $CSSum % 256;
    $CSSum = 256 - $Sum;
    return sprintf("%02X", ($CSSum%256));
}


####################################################################################################
# Function for converting hex files
#
# \return  none
# \retval  none
####################################################################################################
sub Mem_ConvertHexFile {
	my ($ConvMode, $InputFile) = @_;    

	my $FileName = '';

	my @ConvModeList = (
		['SREC2HEX', \&ConvS3recToIntelHexFile, 'srec', 'hex'],
		['HEX2SREC', \&ConvIntelHexFileToS3rec, 'hex', 'srec']
		);

	if(!defined($InputFile) || !defined($ConvMode))
	{
		die "Wrong inputs!\n";
	}
	else
	{
		($FileName) = split /\./, $InputFile;
		
		foreach my $mode (@ConvModeList)
		{
			if($ConvMode eq $mode->[0])
			{
				print "Convert ($mode->[0]) ${FileName}.$mode->[2] -> ${FileName}.$mode->[3]\n";
				($mode->[1])->($FileName . ".$mode->[2]", $FileName . ".$mode->[3]", $FileName . '.raw');
			}
		}
	}
}

################################################################################
# sub ConvS3recToIntelHexFile
################################################################################
#
# Read data from Motorola S-record file and store in Intel hex format
# Uses 32bit (S3) Motorola format
#
# Parameters:
#	filename of srec file (input)
#	filename of intel hex file (output)
#
# returns:
# 	nothing
#
################################################################################
sub ConvS3recToIntelHexFile
{
	# declare local vars
	my ($HexFileName, );
	#$line, $reclen, $offset, $rectyp, $chksum, $data, @data, $offset_expected);
	my ($SrecFileName, $s3line, @s3data);
	my ($s3id, $s3cnt, $s3addr, $data, $s3chksum);
	my ($BaseAddr, $NewBaseAddr, @FileData, $bytecnt, $verify);
	my ($lineCnt, $rec_length);

	$SrecFileName = $_[0];	# SREC in file
    $HexFileName  = $_[1];	# hex out file
	my $RawFileName  = $_[2];	# raw out file

	open(SREC_FILE, "$SrecFileName") or die "$0 ERROR while opening $SrecFileName for read access! ";
	open(HEX_FILE, ">$HexFileName") or die "$0 ERROR while opening $HexFileName for write access! ";
	open(RAW_DATA, "> $RawFileName") or die "Cannot generate RawSrec.txt\n";

	$BaseAddr = 0;	 	    # Initialize base address
	#$offset_expected = 0;	# Initialize expected offset

	# Read SREC hex data
	
	$lineCnt = 0;
	$BaseAddr = 0;
	do
	{
		# quit if end of file is reached
		defined($s3line = <SREC_FILE>) or die "$0 ERROR: Unexpected end of hexfile! ";
		$lineCnt++;

		# Split line into elements
		if ($s3line =~ /^S([a-f\d])([a-f\d]{2})([a-f\d]{8})([a-f\d]*)([a-f\d]{2})$/i)
		#                  ID      byte count  load addr   data       chksum
		{ # If line matches SREC format, convert it (ignore line if SREC)
			$s3id       = hex($1);
			$s3cnt      = hex($2);
			$s3addr     = hex($3);
			$s3chksum   = hex($5);

			$data       =     $4;
			#print $s3line;
			#print("ID $s3id, cnt $s3cnt, addr $s3addr, chk $s3chksum\n\n");
			
			print RAW_DATA $data;
			
			# Split data bytes
			$data =~ s!([a-f\d]{2})!$1:!gi;		# insert ':' after each two chars (=one byte hex)
			@s3data       = split (/:/, $data);	# split into bytes
			foreach (@s3data) {
				$_ = hex($_);					# convert hex string to numbers
			}

			# Verify SREC line checksum
			$verify = $s3cnt 
				      + ($s3addr / 0x1000000) + (($s3addr / 0x10000) & 0xff) + (($s3addr / 0x100) & 0xff) + ($s3addr & 0xff)
					  + $s3chksum;
				
			foreach (@s3data)
			{
				$verify += $_;	# Add all data bytes
			}

			if ( ($verify & 0xff) != 255)
			{
				warn "$0 WARNING: Checksum in input file $HexFileName corrupt! ";
			}
		
			# Convert records
			if ($s3id == 3) {
				# Data record for 32bit address
				
				# do entry for high address if needed
				# (ext.linear addr record 04)
				$NewBaseAddr = $s3addr & 0xFFFF0000;
				if ($BaseAddr != $NewBaseAddr) {
					print HEX_FILE BuildIntelHexRecord( 0,0, 0x04, ($NewBaseAddr/0x1000000)&0xFF, ($NewBaseAddr/0x10000) &0xFF );
					$BaseAddr = $NewBaseAddr;
				}
			
				# data record 00
				print HEX_FILE BuildIntelHexRecord( ($s3addr/0x100)&0xFF, $s3addr &0xFF, 0x00, @s3data );
			}
			
			if ($s3id == 7) {
				# End of file 
				#print HEX_FILE ":00000001FF\n";
			}
				
		}
	}
	# End on eof or end of file record
	until ( ($s3id == 7) or (eof(SREC_FILE)) );

	# Print hex file terminator
	print HEX_FILE ":00000001FF\n";

	close(RAW_DATA);
	close(SREC_FILE);
	close(HEX_FILE);
	
}


################################################################################
# sub BuildIntelHexRecord
################################################################################
# This function formats data into a intel Hex record
# (Helper function for sub WriteIntelHexFile)
#
# Parameters:
# Offset Byte1, Offset Byte2, RecordType, Info/Data-Bytes (n Bytes)
# 	Record-length and checksum will be calculated by this function
#
# Returns:
# String in Intel Hex format, including newline
################################################################################
sub BuildIntelHexRecord
{
	my ($rec_length, $checksum, $ResultString);
	my @IntelHex = @_;	# Take all parameters from function call

	# Create record length field
	$rec_length = @IntelHex - 3;
	unshift(@IntelHex, $rec_length);	# Add rec_length field on left side of array
	# Calculate checksum and build result string
	$checksum = 0;
	$ResultString = ":";
	foreach (@IntelHex)
	{
		$checksum += $_;
		$ResultString = $ResultString . sprintf("%02X", $_);
	}
	$checksum = (0x0 - $checksum) & 0xff;

	# Add checksum to result
	$ResultString = $ResultString . sprintf("%02X\n", $checksum);

	return($ResultString);
}



################################################################################
# sub ConvIntelHexFileToS3rec
################################################################################
#
# Read data from intel hex file and store in Motorola S-record format
# Uses 32bit (S3) Motorola format
# Base address for hex data must be coded with hex record 04.
#
# Parameters:
#	filename of intel hex file (input)
#	filename of srec file (output)
#
# returns:
# 	nothing
#
################################################################################
sub ConvIntelHexFileToS3rec
{
	# declare local vars
	my ($HexFileName, $line, $reclen, $offset, $rectyp, $chksum, $data, @data, $offset_expected);
	my ($SrecFileName, $S3addr, $S3line, $S3checksum, @S3data);
	my ($BaseAddr, $NewBaseAddr, @FileData, $bytecnt, $verify);
	my ($x, $rec_length);

	$HexFileName = $_[0];	# Input file
	$SrecFileName = $_[1];	# SREC out file
	my $RawFileName  = $_[2];	# raw out file

	open(HEX_FILE, "$HexFileName") or die "$0 ERROR while opening $HexFileName for read access! ";
	open(SREC_FILE, ">$SrecFileName") or die "$0 ERROR while opening $SrecFileName for write access! ";
	open(RAW_DATA, "> $RawFileName") or die "Cannot generate RawHex.txt\n";

	# Print S-record header
	printf(SREC_FILE "S00600004844521B\n");

	$BaseAddr = 0;	 	    # Initialize base address
	$offset_expected = 0;	# Initialize expected offset

	# Read Intel hex data
	$rectyp = 0;
	do
	{
		# quit if end of file is reached
		defined($line = <HEX_FILE>) or die "$0 ERROR: Unexpected end of hexfile! ";

		# Split line into elements
		if ($line =~ /^:([a-f\d]{2})([a-f\d]{2})([a-f\d]{2})([a-f\d]{2})([a-f\d]*)([a-f\d]{2})$/i)
		#                1:LENGTH OF  2:OFFSET    3:OFFSET    4:RECORD     5:DATA    6:CHECK-
		#                   RECORD    UPPER BYTE  LOWER BYTE    TYPE                   SUM
		{ # If line matches Intel hex format, convert it (ignore line if not Intel hex)
			$reclen     = hex($1);
			$offset     = hex($2.$3);
			$rectyp     = hex($4);
			$chksum     = hex($6);

			$data       =     $5;
			
			#print RAW_DATA $data;
			
			$data =~ s!([a-f\d]{2})!$1:!gi;		# insert ':' after each two chars (=one byte hex)
			@data       = split (/:/, $data);	# split into bytes

			# Verify line checksum
			$verify = $reclen + ($offset / 0x100) + ($offset & 0xff) + $rectyp + $chksum;
			foreach (@data)
			{
				$verify += hex($_);	# Add all data bytes
			}
			if ( ($verify & 0xff) != 0)
			{
				warn "$0 WARNING: Checksum in input file $HexFileName corrupt! ";
			}

			# Process data
			if ($rectyp==4)
			# 04: Extended linear address record
			{
				$NewBaseAddr = hex($data[0].$data[1]) * 0x10000;
				# printf("Base: 0x%08x\n",$FileBaseAddr);
				if ($NewBaseAddr != $BaseAddr)
				# Don't do anything if same base address is repeated
				{
					$BaseAddr = $NewBaseAddr;
				}
			}

			if ($rectyp==0)
			# 00: Data record
			{
				# A data record in intel hex format will be converted to the same record in Motorola srec format
				# (same address, same number of bytes per line)

				# Convert data strings from intel hex to numbers, store in local array
				@S3data = ();
				$bytecnt = 0;
				foreach (@data)
				{
					print RAW_DATA $_;
					$S3data[$bytecnt] = hex($_);
					$bytecnt++;
				}

				# Convert data record to Motorola S3 format

				# Create address field
				$S3addr = $BaseAddr + $offset;
				for ($x=0;$x<=3;$x++)
				{
					unshift(@S3data, $S3addr & 0xff);	# Add 1 byte of address on left side of array
					$S3addr /= 0x100;					# Get next byte
				}

				# Create record length field
				$rec_length = @S3data + 1;		# record length includes length field, so add 1
				unshift(@S3data, $rec_length);	# Add rec_length field on left side of array

				# Calculate checksum and build S3 format line
				$S3checksum = 0;
				$S3line = "S3";
				foreach (@S3data)
				{
					$S3checksum += $_;
					$S3line = $S3line . sprintf("%02X", $_);
				}
				$S3checksum = (0xff - $S3checksum) & 0xff;

				# Add checksum to result
				$S3line = $S3line . sprintf("%02X\n", $S3checksum);

				# Store converted data in output file
				printf SREC_FILE $S3line;
			}
			# All other Intel Hex record types are ignored!
		}
	}
	# End on eof or end of file record
	until ( ($rectyp==1) or (eof(HEX_FILE)) );

	# Print S-record file terminator
	printf(SREC_FILE "S70500000000FA\n");

	close(RAW_DATA);
	close(HEX_FILE);
	close(SREC_FILE);

}

################################################################################################################
# Help: help information.
# param:  none
# return: none
################################################################################################################
sub Help {
  print "\n# Script ", SCRIPT_NAME, " V", SCRIPT_VERSION;
  print STDOUT <<EOH;

  
This script analyes the flash hex dump for eeprom emulation and dumps for external eeprom.

Options:
  -hex         Name of hex file(s) with flash dump
  -s19         Name of s19 file(s) with flash dump
  -txt         Name of txt file(s) with flash dump
  -xml         Name of XML file with layout info.

  -format      xml2txt           -> input: xml file with layout
                                    output: txt files for each sector
					
               txt2xml           -> input: txt files, one file for each sector
                                    output: xml file with layout and text file with block overview
					
               hex2xml (default) -> input: hex files
                                    output: xml file with layout and text file with block overview
				   
               s192xml           -> input: s19 files
                                    output: xml file with layout and text file with block overview

									xml2hex           -> input: xml file with layout
                                    output: hex files with one file for each sector
					
               eep2xml              used for external eeprom
                                 -> input: txt files which contains eeprom data, one file for each eeprom dump
                                    output: xml file with layout and block info				

               xml2eep              used for external eeprom
                                 -> input: xml file with layout
                                    output: txt files which contains eeprom data, one file for each eeprom dump

  -cpu         Controller type, supported: 
                                    IFX_DEVICE3, IFX_DEVICE4, IFX_HSM
                                    JDP_DEVICE2, JDP_DEVICE3, JDP_DEVICE4, JDP_HSM
                                    TI_CARINA, TI_GLADIATOR, TI_CORONA
                                    MPC56XX
                                    NEC_V850R1X_16K, NEC_V850R1X_16K_REDUCED
									NEC_V850R1X_32K, NEC_V850R1X_32K_REDUCED
									NEC_V850XX4_32K, NEC_V850XX4_64K
                                    SPI_FLASH
									STV0991
									RENESAS_RH850P1X_DEVICE3, RENESAS_RH850P1X_DEVICE3_REDUCED
									RENESAS_RH850P1X_DEVICE4, RENESAS_RH850P1X_DEVICE4_REDUCED
									RENESAS_RH850P1X_DEVICE5, RENESAS_RH850P1X_DEVICE5_REDUCED

  [-config]    Xml config file from make
  [-checksum]  Type of used checksum for header and blocks, default is CRC (only for older fee versions)
                    -checkcum=add use ADD16/32 
                    -checkcum=crc use CRC16/32 
  [-flashadr]  Generate flash address of block in report file, default is no
                    -flashadr no: flash address is not generated in pagelaout txt file
                    -flashadr yes: flash address is generated in pagelaout txt file
  
  -h           Display this help

  -changelog   Display changelog information

  Example for usage:
    perl $0  -cpu MPC56XX -format HEX2XML -hex flash_dump.hex

EOH

exit(0);
}

################################################################################################################
# Changelog: Changelog information.
# param:  none
# return: none
################################################################################################################
sub ChangeLog {
  print "\n# Script ", SCRIPT_NAME, " V", SCRIPT_VERSION;
  print STDOUT <<EOH;

  

################################################################################################################################################################
# Change log
################################################################################################################################################################
# Version 2.11 - 31.10.2013
#
# - New option -flashadr yes: generates in _pagelayout.txt the flash address of the blocks
# - New warnings:
#      if Configured length of block in Fee_Report.txt does not match with the length stored in the block header of the block in the flash
#	  if for blocks which are configured as redundant one copy is missing
# - Hex File generation (format xml2hex): Generates not only hex files for different sectors, also hex file which contents all sectors is generated: HexFileForAllSectors.hex	  
#
################################################################################################################################################################
# Version 2.12 - 12.11.2013
#
# - In previous version if txt files are taken as input, then for all sectors the dummy start address 0xCAFEEAFFE is taken (this was the address in xml file), if this xml file
#  was used as input for generation hex files this fails. Now instead of the dummy address a valid address (from the cpu specific flash description) for each sector is taken.
#
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.13 - 03.01.2014
#
# - Change sector size for NEC_V850R1X to 4x6kB. The rest of 6kB of data flash is used for crash data which are written from application direct with Fls interfaces.
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.14 - 11.02.2014
#
# - Add ST STV0991.
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.15 - 29.04.2014
#
# - Change base address for STV0991
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.16 - 23.05.2014
#
# - Change page size for RH850R1X from 8 byte to 4 byte
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.17 - 13.06.2014
#
# - Bugfix for reading hexfiles, relevant if sector start is not aligned with hex line length.
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.18 - 13.06.2014
#
# - Support of NEC_V850P1X, Support of reading s19 record files.
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.19 - 18.06.2014
#
# - No warning persistent id has changed for INVALIDATED blocks.
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.20 - 02.07.2014
#
# - Correct sector order for undef and request to erase sectors.
#  
################################################################################################################################################################
#
#
################################################################################################################################################################
# Version 2.21 - 01.08.2014
#
# - Small changes
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.22 - 12.08.2014
#
# - Bugfix of function for reading read hex file
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.23 - 15.08.2014
#
# - Support of start marker and clone marker
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.24 - 18.08.2014
#
# - Add IFX, JDP HSM flash
# - For s19 files now any extensions possible (.srec, .s19, ...)
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.25 - 29.10.2014
#
# - Fix for warning Second copy for block above (...) is missing
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.26 - 12.11.2014
#
# - Fix for report related to security level
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.27 - 24.11.2014
#
# - Support of IFX Device4
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.28 - 02.12.2014
#
# - Correct flash size for IFX Device4
#  
################################################################################################################################################################
#
################################################################################################################################################################
# Version 2.29 - 08.12.2014
#
# - Differentiation between V850xx4 32k and 64k (NEC_V850XX4_32K, NEC_V850XX4_64K)
# - Differentiation between V850R1x 16k and 32k (NEC_V850R1X_16K, NEC_V850R1X_32K)
# - Support of reduced Layout for V850R1x and V850P1x (NEC_V850R1X_16K_REDUCED, NEC_V850R1X_32K_REDUCED, NEC_V850P1X_REDUCED)
#
################################################################################################################################################################
################################################################################################################################################################
# Version 2.30 - 14.04.2014
#
# - Configuration of IFX_DEVICE3_PRE removed
# - Support of:	RENESAS_RH850P1X_DEVICE3, RENESAS_RH850P1X_DEVICE3_REDUCED,
# 			   	RENESAS_RH850P1X_DEVICE4, RENESAS_RH850P1X_DEVICE4_REDUCED,
#				RENESAS_RH850P1X_DEVICE5, RENESAS_RH850P1X_DEVICE5_REDUCED
#               Supported bit7 skipping, modfied the functions Mem_CheckBlockHeader() & Mem_GenerateReport()
#
################################################################################################################################################################
EOH

exit(0);
}
