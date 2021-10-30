#!/usr/local/bin/perl


$count = 0;
while (<STDIN>) {

    chomp;
    $l = $_;
    if ( $l !~/^#/ ) {
         @line = split /\t/, $_;

         print ($line[0]-100/16*9)*($line[0]-100/16*9)/(100/16*9)
         +($line[1]-100/16*3)*($line[1]-100/16*3)/(100/16*3)
         +($line[2]-100/16*3)*($line[2]-100/16*3)/(100/16*3)
         +($line[3]-100/16)*($line[3]-100/16)/(100/16), "\n";
    }

}

for ($i=0; $i<=$#data; $i++) {
    print $data[$i]/$count, "\t";
}
print "\n";
print $count , "\n";
