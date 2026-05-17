import os
import math


def plus_one(x):
    return x + 1    

def square_root(x): 
    return math.sqrt(x)

def get_env_variable(var_name, default_value=None):
    return os.getenv(var_name, default_value)   
def is_even(x):
    return x % 2 == 0
def factorial(x):
    if x < 0:
        raise ValueError("Factorial is not defined for negative numbers")
    if x == 0 or x == 1:
        return 1
    result = 1
    for i in range(2, x + 1):
        result *= i
    return result


print(plus_one(5))  
print(square_root(16))
print(get_env_variable('HOME'))
print(is_even(4))


print("i am fucking baord")

print("what should i do")

print("lets play a game")


print("lets goooo")


a = 123498
b = 81669


print(a + b)





