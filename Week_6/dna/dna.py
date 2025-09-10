import csv
import sys


def main():

    # Check for command-line usage
    if len(sys.argv) != 3:
        sys.exit("python dna.py data.csv sequence.txt")

# Read database file into a variable
# Open csv file and read its content into a list called database
    database = []
    with open(sys.argv[1], 'r') as file:
        reader = csv.DictReader(file)  # uses DictReader because it's a list with dicts inside.
        for row in reader:  # iterate over each row and add it to the list(array) as dicts.
            database.append(row)

# Read DNA sequence file into a variable
# Open sample file and read its content into a simple variable because it's just a string.
    with open(sys.argv[2], 'r') as file:
        dna_sequence = file.read()

# Store the subsequence strings [AGAT, AATG, TATC] in a list. In our database the subsequences are the keys, except the first one that is name.
# The .keys() method returns the keys of a dictionary as a list. This extract the headers of the database file.
# output: subsequences = [AGAT, AATG, TATC]. We dont want name, we want keys from the 1st variable onwards[1:].
    subsequences = list(database[0].keys())[1:]

# Check database for matching profiles
    result = {}  # output: result ={'AGAT': 17, 'AATG':22, 'TATC':19}
# Find longest match of each STR in DNA sequence and store the results into a dictionary called result
    for subsequence in subsequences:  # iterate over each subsequence as find the longest_match of each subsequence, add to result
        result[subsequence] = longest_match(dna_sequence, subsequence)

# Loop over each STR and compare against DNA's sample STR count
    for person in database:
        match = 0
        for subsequence in subsequences:
            if int(person[subsequence]) == result[subsequence]:
                match += 1

        if match == len(subsequences):
            print(person["name"])
            return

    print("No match")


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seqeuence, return longest run found
    return longest_run


main()
