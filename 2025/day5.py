import sys

numFreshIds = 0
ranges = []
ids = []

inputPhase1 = True
while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    if line == '\n':
        inputPhase1 = False
        continue

    line = line.replace('\n', '')

    if inputPhase1:
        num1, num2 = line.split('-')
        ranges.append([int(num1), int(num2)])
    else:
        ids.append(int(line))


    # ==========================================================


# Merge overlapping intervals with each other
ranges.sort()
mergedIntervals = [[-1, -1]] # dummy data

for interval in ranges:
    if interval[0] <= mergedIntervals[-1][1]:
        mergedIntervals[-1][1] = max(interval[1], mergedIntervals[-1][1])
    else:
        mergedIntervals.append(interval)

mergedIntervals.pop(0) # remove the dummy data value


for mergedInterval in mergedIntervals:
    numFreshIds += mergedInterval[1] - mergedInterval[0] + 1

# My brute force attempt that just exploded because of memory overuse every time
# allowedIds = set()
# for interval in ranges:
#     for num in range(interval[0], interval[1] + 1):
#         allowedIds.add(num)
#     print(interval, 'finished!')

# print(len(allowedIds))

print(numFreshIds)