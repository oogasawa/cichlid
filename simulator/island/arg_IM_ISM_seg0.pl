

$PROGRAM_NAME="IM_ISM_seg0";

$PROGRAM_DESCRIPTION="Simulation of number of segregation sites, under the islad model.";

$ARGUMENT{deme_num}->{description}="number of demes.";
$ARGUMENT{deme_num}->{type}="unsigned int";
$ARGUMENT{deme_num}->{var}="nDemes";
$ARGUMENT{deme_num}->{init}="1";


$ARGUMENT{deme_size}->{description}="size of a deme.";
$ARGUMENT{deme_size}->{type}="unsigned int";
$ARGUMENT{deme_size}->{var}="demeSize";
$ARGUMENT{deme_size}->{init}="0";


$ARGUMENT{generation}->{description}="number of generations.";
$ARGUMENT{generation}->{type}="unsigned int";
$ARGUMENT{generation}->{init}="0";


$ARGUMENT{interval}->{description}="output interval.";
$ARGUMENT{interval}->{type}="unsigned int";
$ARGUMENT{interval}->{init}="1";

$ARGUMENT{length}->{description}="length of chromosome.";
$ARGUMENT{length}->{type}="double";
$ARGUMENT{length}->{init}="1.0";

$ARGUMENT{migration}->{description}="migration rate.";
$ARGUMENT{migration}->{type}="double";
$ARGUMENT{migration}->{init}="0.0";


$ARGUMENT{mutation}->{description}="mutation rate per 1cM.";
$ARGUMENT{mutation}->{type}="double";
$ARGUMENT{mutation}->{init}="0.0";


$ARGUMENT{seq}->{description}="number of sequences to be compaired.";
$ARGUMENT{seq}->{type}="unsigned int";
$ARGUMENT{seq}->{var}="seqs";
$ARGUMENT{seq}->{init}="2";


$ARGUMENT{seed}->{description}="seed for RNG.";
$ARGUMENT{seed}->{type}="unsigned int";
$ARGUMENT{seed}->{init}="0";



$TEST="
if (args.generation==0 || args.length==0) {
    usage();
    exit(1);
}";

