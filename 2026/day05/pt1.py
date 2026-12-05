import sys
from collections import defaultdict

foundNums = defaultdict(lambda: float('inf'))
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

    return newString


def backtrack(curString, buttonsPressed):
    if buttonsPressed == 3:
        return
    # Memoization - don't repeat work? Does the buttonsPressed increment need to happen before this? idk but it worked
    if foundNums[curString] != float('inf') and foundNums[curString] < buttonsPressed:
        return

    buttonsPressed += 1
    for button in buttons:
        newString = pressButton(curString, button)
        foundNums[newString] = buttonsPressed
        backtrack(newString, buttonsPressed)
    
    return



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
    

backtrack('0', 0)
print('Sum of all reachable numbers:', sum(map(lambda x: int(x), foundNums.keys())))
