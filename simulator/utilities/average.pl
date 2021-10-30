#!/usr/local/bin/perl

$count = 0;
while (<STDIN>) {

    chomp;
    $l = $_;
    if ( $l !~/^#/ ) {
         @line = split /\t/, $_;
         
         
         for ($i=0; $i<=$#line; $i++) {
             $data[$i] += $line[$i];
         }
         $count++;
    }

}

for ($i=0; $i<=$#data; $i++) {
    print $data[$i]/$count, "\t";
}
print "\n";
print $count , "\n";
