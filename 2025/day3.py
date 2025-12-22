import sys

totalSum = 0

while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')

    # direction = line[0]
    # num = int(line[1:])
    # ==========================================================

    pointers = [0] * 12
    # bestNum = 0

    prevPointerIdx = -1
    for pointer in range(12):
        # Find largest number not within last k digits and ahead of previous pointer
        tempLen = len(line) - (12 - pointer - 1)

        maxIndex = prevPointerIdx + 1
        for i in range(prevPointerIdx + 1, tempLen):
            if int(line[i]) > int(line[maxIndex]):
                maxIndex = i
        
        pointers[pointer] = maxIndex
        prevPointerIdx = maxIndex
    
    bestNum = int( line[pointers[0]] + line[pointers[1]] + line[pointers[2]] + line[pointers[3]] + line[pointers[4]] + line[pointers[5]] + line[pointers[6]] + line[pointers[7]] + line[pointers[8]] + line[pointers[9]] + line[pointers[10]] + line[pointers[11]])
    
    totalSum += bestNum
    print(pointers, bestNum)

print(totalSum)