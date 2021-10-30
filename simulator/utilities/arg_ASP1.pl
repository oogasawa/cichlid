

$PROGRAM_NAME="ASP1";

$PROGRAM_DESCRIPTION="Simulation of affected sib pair pedigrees. Number of trait locus is one.";

$ARGUMENT{freq}->{description}="frequency of the trait gene.";
$ARGUMENT{freq}->{short}="f";
$ARGUMENT{freq}->{type}="double";
$ARGUMENT{freq}->{init}="0.0";

$ARGUMENT{num_markers}->{description}="number of markers.";
$ARGUMENT{num_markers}->{short}="m";
$ARGUMENT{num_markers}->{type}="unsigned int";
$ARGUMENT{num_markers}->{var}="nMarkers";
$ARGUMENT{num_markers}->{init}="0";

$ARGUMENT{penet_homo}->{description}="penetrance of homozygotes.";
$ARGUMENT{penet_homo}->{type}="double";
$ARGUMENT{penet_homo}->{var}="homo";
$ARGUMENT{penet_homo}->{init}="1.0";

$ARGUMENT{penet_hetero}->{description}="penetrance of heterozygotes.";
$ARGUMENT{penet_hetero}->{type}="double";
$ARGUMENT{penet_hetero}->{var}="hetero";
$ARGUMENT{penet_hetero}->{init}="1.0";

$ARGUMENT{pos}->{description}="position of trait locus.";
$ARGUMENT{pos}->{short}="p";
$ARGUMENT{pos}->{type}="double";
$ARGUMENT{pos}->{init}="0.0";

$ARGUMENT{space}->{description}="distance betweeen markers.";
$ARGUMENT{space}->{type}="double";
$ARGUMENT{space}->{init}="0.0";

$ARGUMENT{rep}->{description}="number of ASPs to be generated.";
$ARGUMENT{rep}->{short}      ="r";
$ARGUMENT{rep}->{type}       ="unsigned int";
$ARGUMENT{rep}->{init}       ="1";


$TEST="
if (args.rep==0) {
    usage();
    exit(1);
}";

