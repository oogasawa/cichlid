#!/usr/local/bin/perl

use Parallel::ForkManager;

($SENARIO, $TEST) = @ARGV;

#
# Default value of parameters.
#

# Path to the simulation programs.
$PROG_PATH='/home/oogasawa/bio/cichlid-0.3/simulator/island/';

# Number of parallele processes.
$NUMBER_OF_PROCESSES=1;

# Number of Replications.
$REPLICATIONS=1;

# The first number of replicatation counter.
$REP_COUNTER_STARTS_AT=1;

# Base name of the output file.
$BASE="foo";
#$FILENAME=$BASE;

# Extention of the output file.
$EXT="out";

$REP="0";

# Output file name pattern.
# $REP is the value of the replication counter.
#$FILENAME="$BASE.$REP.$EXT";

#-----------------------------

require $SENARIO;

#-----------------------------

sub make_command_string {

    my $rep = shift @_;
    my $cmd = $PROGRAM;

    # Number of demes.
    if ($DEMES) {
        $cmd .= " --deme-num=$DEMES";
    }

    if ($DEMES && $POPULATION_SIZE) {
        $cmd .= " --deme-size=" . int($POPULATION_SIZE/$DEMES);
    }

    # Number of generations to be simulated.
    if ($GENERATIONS) {
        $cmd .= " --generation=$GENERATIONS";
    }

    # Interval of generations to be outputed results.
    if ($INTERVAL) {
        $cmd .= " --interval=$INTERVAL";
    }

    # Length of the chromosome.
    if ($LENGTH) {
	$cmd .= " --length=$LENGTH";
    }

    # Migration rate.
    if ($MIGRATION) {
        $cmd .= " --migration=$MIGRATION";
    }

    # Mutation rate.
    if ($MUTATION) {
        $cmd .= " --mutation=$MUTATION";
    }

    # A seed for random number generator.
    if ($SEED) {
        $cmd .= " --seed=$SEED";
    }
    else {
        $cmd .= " --seed=" . int( rand(100000000) );
    }


    # Number of sequences to be compaired
    if ($NUMBER_OF_SEQUENCES) {
	$cmd .= " --seq=$NUMBER_OF_SEQUENCES";
    }

    # The name of an output file.
    if ($FILENAME) {
        $cmd .= " > $FILENAME";
    }
    else {
	$cmd .= " > $BASE.$rep.$EXT";
    }

    return $cmd;
}


sub run {

    $now = localtime();
    print STDERR "fork_it.pl started at: ", $now, "\n";

    my $pm = new Parallel::ForkManager($NUMBER_OF_PROCESSES);
    for $REP (0..$REPLICATIONS) {
	$pm->start and next;

        if ( $REP%10 == 0 && $REP%100 != 0) {
            print STDERR ".";
        }
        if ( $REP%100 == 0) {
            print STDERR "*";
	}	
        my $cmd = make_command_string($REP);

        if ($TEST) {
            print $cmd, "\n";
        }
        else {
            system($cmd);
        }
	$pm->finish;
    }
    $pm->wait_all_children;

    $now = localtime();
    print STDERR "fork_it.pl ended at: ", $now, "\n";
}

