import sys

buttons = None


def pressButton(curString, button):
    # bksp
    if button[0] == 'b':
        newString = curString[:-1] if len(curString) > 1 else '0'
    # oct
    elif button[0] == 'o':
        newString = oct(int(curString))[2:]
    # A->B
    elif len(button) >= 2 and button[1] == '-':
        nums = button.split('->')
        newString = curString.replace(nums[0], nums[1])
    # /A
    elif button[0] == '/':
        num = int(button[1:])
        newString = str(int(curString) // num)
    # *A
    elif button[0] == '*':
        num = int(button[1:])
        newString = str(int(curString) * num)
    # A
    else:
        newString = curString + button if curString != '0' else button

    if len(newString) <= 4:
        return newString
    else:
        return curString


# The recursive backtracking should've worked, but hit python's shallow recursion limit
# Therefore do it iteratively
def bfs_kinda():
    foundNums = set('0')
    newNumsFound = set('0')

    while len(newNumsFound) != 0:
        newNumsFound = set()
        for curString in foundNums:
            for button in buttons:
                newString = pressButton(curString, button)
                if newString == curString:
                    continue
                if newString not in foundNums:
                    newNumsFound.add(newString)
        
        foundNums = foundNums.union(newNumsFound)
        
    return sum(map(lambda x: int(x), foundNums))



while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')
    line = line.replace('[', '')
    line = line.replace(']', '')
    buttons = line.split()

    # print(num)
    # ==========================================================
    

solution = bfs_kinda() # curse you python recursion limit!
print('Sum of all reachable numbers:', solution)
