import sys

totalSum = 0

rawData = [] # Array of strings, basically the raw input
data = [] # 2D array where each element is one number (IN STRING FORM)

'''
Key insight: the operator is always placed at the beginning of the line. This 
looks like the easiest way to check for column width
'''

def extractColumn(colStart, colWidth):
    for i in range(len(data) - 1):
        data[i].append(rawData[i][colStart : colStart + colWidth])
    
    data[-1].append(rawData[-1][colStart])


while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')
    rawData.append(line)
    data.append([])
    # ==========================================================

# Iterate through the last line of operators and use it to capture the above lines with correct width
colWidth = 1
colStart = 0
for i in range(1, len(rawData[-1])):
    if rawData[-1][i] == ' ':
        colWidth += 1
    else:
        extractColumn(colStart, colWidth - 1)
        colWidth = 1
        colStart = i

extractColumn(colStart, colWidth) # Last column got missed otherwise


fullTotal = 0
for col in range(len(data[0])):
    op = data[-1][col]
    curTotal = 0 if op == '+' else 1
    
    colWidth = len(data[0][col])
    for digitNum in range(colWidth):
        concatenatedDigits = ''
        for row in range(len(data) - 1):
            digit = data[row][col][digitNum]
            concatenatedDigits += digit if digit != ' ' else ''
            
        # print(concatenatedDigits)
        if op == '*':
            curTotal *= int(concatenatedDigits)
        else:
            curTotal += int(concatenatedDigits)
    
    fullTotal += curTotal


print(fullTotal)
