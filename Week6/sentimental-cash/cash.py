while True:
    user_input = input("Change owed $: ")
    try:
        cents = float(user_input)
        if cents < 0:
            print("Negative numbers are not allowed. Please enter a non-negative number.")
        else:
            break  # Exit the loop if the number is valid and non-negative
    except ValueError:
        print("That's not a valid number. Please try again.")

cents = cents *100
quarters = 0
while(cents>=25):
    cents = cents -25
    quarters = quarters + 1

dimes = 0
while(cents>=10):
    cents = cents - 10
    dimes = dimes + 1

nickels = 0
while(cents >= 5):
    cents = cents - 5
    nickels = nickels + 1

pennies = 0
while(cents>=1):
    cents = cents -1
    pennies = pennies + 1

sum = quarters + dimes + nickels + pennies
print(sum)
