import sys


def hasRepeatedDigits(num):
    numStr = str(num)

    seenSet = set()
    seenDict = {}
    for i, char in enumerate(numStr):
        # print('iterated')
        for checks in range(len(numStr)):
            # print('i:', i, 'checks', checks)
            # print('hello:', numStr[i:(i + checks + 1)], numStr[(i + checks + 1):(i + checks + 1 + 1) + checks])
            if numStr[i:(i + checks + 1)] == numStr[(i + checks + 1):(i + checks + 1 + 1) + checks]:
                return True
            
    return False

def isONLYRepeatedDigits(num):
    numStr = str(num)

    # seenNums = set()
    for numDigits in range(1, len(numStr)):
        onlyPatterns = True
        pattern = numStr[0:numDigits]
        index = numDigits
        # print("Pattern!", pattern)
        while index < len(numStr) and onlyPatterns:
            # print("index:", index, "region:", numStr[index:index+numDigits])
            if numStr[index:index+numDigits] != pattern:
                onlyPatterns = False
                break
            index += numDigits
        
        if onlyPatterns:
            return True
    
    return False


def idontwannatalkaboutit(num):
    numStr = str(num)
    if len(numStr) % 2 != 0:
        return False
    
    numDigits = len(numStr) // 2
    if numStr[0:numDigits] == numStr[numDigits:]:
        return True
    else:
        return False


curSum = 0


# print('11:', idontwannatalkaboutit(11))
# print('13:', idontwannatalkaboutit(13))
# print('25:', idontwannatalkaboutit(25))
# print('1010:', idontwannatalkaboutit(1010))
# print('102349102349:', idontwannatalkaboutit(102349102349))

# exit(0)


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

    ranges = line.split(',')
    print(ranges)

    for numRange in ranges:
        start, end = numRange.split('-')
        start = int(start)
        end = int(end)

        for myNum in range(start, end + 1):
            if isONLYRepeatedDigits(myNum): # only change to solve part 1 is to switch to using idontwannatalkaboutit
                # print(myNum)
                curSum += myNum

print(curSum)