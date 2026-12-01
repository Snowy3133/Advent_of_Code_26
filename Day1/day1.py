
import math

#----------PART 1----------

#----------HELPERS----------

def get_top_three(dictionary):
    large = (0,0)
    med = (0,0)
    small = (0,0)

    for key in dictionary:
        if dictionary[key] > small[1]:
            small = (key, dictionary[key])
            if small[1] > med[1]:
                small, med = med, small
                if med[1] > large[1]:
                    med, large = large, med

    return [large, med, small]

#----------SOLUTION----------
def solution_part_1():
    ids = []

    file = open("input.txt", "r")

    for line in file:
        ids.append(line.strip())

    file.close()

    frequency = {}

    for id in ids:
        if id not in frequency:
            frequency[id] = 1
        else:
            frequency[id] += 1


    most_common_ids = get_top_three(frequency)

    result = 1

    for id in most_common_ids:
        result *= int(id[0])

    return result

#----------PART 2----------

#----------HELPERS----------

def get_bottom_three(dictionary):
    large = (0,math.inf)
    med = (0,math.inf)
    small = (0,math.inf)

    for key in dictionary:
        if dictionary[key] < small[1]:
            small = (key, dictionary[key])
            if small[1] < med[1]:
                small, med = med, small
                if med[1] < large[1]:
                    med, large = large, med

    return [large, med, small]

#----------SOLUTION----------
def solution_part_2():
    ids = []

    file = open("input.txt", "r")

    for line in file:
        ids.append(line.strip())

    file.close()

    frequency = {}

    for id in ids:
        if id not in frequency:
            frequency[id] = 1
        else:
            frequency[id] += 1
    
    least_common_ids = get_bottom_three(frequency)

    result = 1

    for id in least_common_ids:
        result *= int(id[0])

    return result



print(solution_part_1())
print(solution_part_2())

