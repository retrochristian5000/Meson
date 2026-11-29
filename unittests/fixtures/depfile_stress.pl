# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 WHP contributors

use strict;
use warnings;

# Generate a deterministic deep depfile with a shared escaped prerequisite
# and a cycle. Keep this tool independent of Meson's Python parser.
@ARGV == 1 && $ARGV[0] =~ /\A[1-9][0-9]{0,4}\z/
    or die "Usage: perl depfile_stress.pl DEPTH (1..99999)\n";
my $depth = int($ARGV[0]);

for my $index (0 .. $depth - 1) {
    my $next = $index + 1;
    print "node$index: node$next common\\ header.h\n"
        or die "Cannot write dependency fixture: $!\n";
}
print "node$depth: node0 common\\ header.h end\$\$.h\n"
    or die "Cannot write dependency fixture: $!\n";
close STDOUT or die "Cannot flush dependency fixture: $!\n";
