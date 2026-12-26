"""Read-only complete byte comparison. This is the only step that opens the August target."""
import argparse
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).absolute().parent))
from project import TARGET_SHA, TARGET_SIZE, read, sha


def compare(reference, candidate):
    if reference.samefile(candidate):
        raise ValueError('Expected independent files')
    a, b = read(reference), read(candidate)
    if len(a) != TARGET_SIZE or sha(a) != TARGET_SHA:
        raise ValueError('Not the specified August 2013 reference')
    changes = 0
    first = None
    for i, (x, y) in enumerate(zip(a, b)):
        if x != y:
            changes += 1
            if first is None:
                first = i
    if len(a) != len(b) and first is None:
        first = min(len(a), len(b))
    changes += abs(len(a)-len(b))
    equal = a == b
    if equal != (changes == 0) or (equal and sha(b) != TARGET_SHA):
        raise RuntimeError('Independent comparisons disagree')
    return dict(equal=equal, reference_size=len(a), candidate_size=len(b),
                reference_sha256=sha(a), candidate_sha256=sha(b),
                different_positions=changes, first_difference=first, ignored_ranges=[])


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('reference', type=Path)
    cli.add_argument('candidate', type=Path)
    args = cli.parse_args()
    result = compare(args.reference, args.candidate)
    print(json.dumps(result, indent=2))
    sys.exit(0 if result['equal'] else 1)
