import csv
import sys


def main():

    # TODO: Check for command-line usage
    if len(sys.argv) != 3:
        print("Please enter 3 arguments")
        sys.exit(1)

    # TODO: Read database file into a variable
    rows = []
    with open(sys.argv[1]) as file:
        reader = csv.DictReader(file)
        for row in reader:
            rows.append(row)

    # TODO: Read DNA sequence file into a variable
    with open(sys.argv[2], encoding="utf-8") as f:
        read_data = f.read()
        #read data is the sequence that we need to check
   # print (read_data)

    # TODO: Find longest match of each STR in DNA sequence
    STR_List = reader.fieldnames
    # to add the sequences in the file like AGAT, ACGT and so on
    STR_List.remove("name")
    # remove the first field, being "names"
    DNA_Info = {}  # create dictionary with kay and value pairs
    for STR in STR_List:
        DNA_Info[STR] = longest_match(read_data, STR)
    # print (DNA_Info)
    # print(STR_List)

    # TODO: Check database for matching profiles
    for people in rows:
        match = True
        for STR in STR_List:
            # compare the given sequence to each person in database
            if int(people[STR]) != DNA_Info[STR]:
                match = False
                break
        if match == True:
            print(people["name"])
            sys.exit(0)

    print("No match")
    return


# code given already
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
