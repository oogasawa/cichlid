

$PROGRAM_NAME="dist2rec2";

$PROGRAM_DESCRIPTION="Convert map distance to recombination rate (3D type)";

$ARGUMENT{from}->{description}="least number of map distance in a coordinate";
$ARGUMENT{from}->{short}="f";
$ARGUMENT{from}->{type}="double";
$ARGUMENT{from}->{init}="0.0";

$ARGUMENT{to}->{description}="max number of map distance in a coordinate";
$ARGUMENT{to}->{short}="t";
$ARGUMENT{to}->{type}="double";
$ARGUMENT{to}->{init}="0.0";

$ARGUMENT{interval}->{description}="inverval of points to be outputted.";
$ARGUMENT{interval}->{type}="double";
$ARGUMENT{interval}->{short}="i";
$ARGUMENT{interval}->{init}=1.0;

$ARGUMENT{map}->{description}="genetic map function. (Rao or Felsenstein)";
$ARGUMENT{map}->{type}="string";


#$TEST="
#if (args.rep==0) {
#    usage();
#    exit(1);
#}";

