from cs50 import get_int

while True:
    height = get_int("Height: ")
    if height > 0 and height < 9:
        break
 # start looping from 1 until height(including height).
for row in range(1, height+1):  # height is total number of rows
    for element in range(height):  # iterates over each element inside a single row
        if element < height-row:
            print(" ", end="")  # prevent new line after each space
        else:
            print("#", end="")
    print()  # move to next line after finishing the row