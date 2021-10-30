$PROGRAM_NAME="mendel1";

$PROGRAM_DESCRIPTION="Simulation of Mendelian segregation. One loci version.";

$ARGUMENT{cross}->{description}="number of crosses";
$ARGUMENT{cross}->{short}      ="c";
$ARGUMENT{cross}->{type}       ="unsigned int";
$ARGUMENT{cross}->{init}       ="1";

$ARGUMENT{rep}->{description}="number of replications";
$ARGUMENT{rep}->{short}      ="r";
$ARGUMENT{rep}->{type}       ="unsigned int";
$ARGUMENT{rep}->{init}       ="1";

$ARGUMENT{seed}->{description}="A seed for random number generator";
$ARGUMENT{seed}->{short}      ="s";
$ARGUMENT{seed}->{type}       ="unsigned int";
$ARGUMENT{seed}->{init}       ="0";



$TEST="
if (args.rep==0) {
    usage();
    exit(1);
}";
