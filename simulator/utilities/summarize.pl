#!/usr/local/bin/perl

# 多数のタブ区切りデータファイルを読み込み、
# それぞれのファイルで対応するセルについて平均を取る。

# 例: 
#   ls foo.*.out | summarize.pl > result.txt
#

main();

sub main {

    my (%data, @sum, @a_line, @filenames);

    # read filenames. 
    while (<STDIN>) {
	chomp;
	push @filenames, $_;
    }

    # read data.
    foreach $filename ( @filenames ) {
	open(DATA, $filename);
	while (<DATA>) {
	    chomp;
	    my $line = $_;
	    if ( $line =~ /^\s*([0-9]+)\s(.+)/ ) {
		push @{ $data{$1} }, $2;
	    }
	}
	close DATA;
    }

    # summarize data.
    foreach my $k ( sort { $a <=> $b} keys %data ) {
	@sum = ();
	@a_line = @{ $data{$k} };
	foreach $a ( @a_line ) {
	    @l = split /\t/, $a;

	    for ($col=0; $col<= $#l; $col++)  {
		$sum[$col] += $l[$col];
	    }
	}
	
	print $k;
	for ($col=0; $col<=$#l; $col++) {
	    $sum[$col] /= ($#a_line + 1);
	    print "\t", $sum[$col];
	}
	print "\n";
    }

}
