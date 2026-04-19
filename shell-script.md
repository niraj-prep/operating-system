# Shell Scripting Guide - Bash Automation


## What is Shell Scripting?

**Shell Script** = A program that runs Linux/Unix commands automatically

**Why use it?**
- Automate repetitive tasks
- Run multiple commands at once
- Save time and effort
- Schedule tasks to run automatically
--

## Getting Started

### Creating Your First Script

**Step 1: Create a file**
```bash
nano hello.sh
```

**Step 2: Type this code**
```bash
#!/bin/bash
echo "Hello, World!"
```

**Step 3: Save**
```
Ctrl+X then Y then Enter
```

**Step 4: Make it executable**
```bash
chmod +x hello.sh
```

**Step 5: Run it**
```bash
./hello.sh
```

**Output:**
```
Hello, World!
```



```bash
#!/bin/bash

name="Alice"
age=30

echo "My name is $name"
echo "I am $age years old"
echo "Next year I'll be $((age + 1))"
```

**Output:**
```
My name is Alice
I am 30 years old
Next year I'll be 31
```



### Arithmetic Operations

```bash
#!/bin/bash

a=10
b=3

# Method 1: Using $(( ))
sum=$((a + b))
diff=$((a - b))
product=$((a * b))
quotient=$((a / b))
remainder=$((a % b))

echo "Sum: $sum"
echo "Difference: $diff"
echo "Product: $product"
echo "Quotient: $quotient"
echo "Remainder: $remainder"
```

**Output:**
```
Sum: 13
Difference: 7
Product: 30
Quotient: 3
Remainder: 1
```


### If-Else Statement

```bash
#!/bin/bash

age=18

if [ $age -ge 18 ]
then
  echo "You are an adult"
else
  echo "You are a minor"
fi
```

### If-Elif-Else

```bash
#!/bin/bash

score=75

if [ $score -ge 90 ]
then
  echo "Grade: A"
elif [ $score -ge 80 ]
then
  echo "Grade: B"
elif [ $score -ge 70 ]
then
  echo "Grade: C"
else
  echo "Grade: F"
fi
```

### For Loop

```bash
#!/bin/bash

# Loop through numbers
for i in 1 2 3 4 5
do
  echo "Number: $i"
done

# Loop with range
for i in {1..5}
do
  echo "Count: $i"
done

# Loop with step
for i in {0..10..2}
do
  echo "Even: $i"
done

# Loop through array
fruits=("apple" "banana" "orange")
for fruit in "${fruits[@]}"
do
  echo "Fruit: $fruit"
done

# Loop through files
for file in *.txt
do
  echo "File: $file"
done
```

### While Loop

```bash
#!/bin/bash

# Basic while loop
counter=1
while [ $counter -le 5 ]
do
  echo "Count: $counter"
  counter=$((counter + 1))
done

# While with condition
while [ $counter -gt 0 ]
do
  echo "Value: $counter"
  counter=$((counter - 1))
done

# Infinite loop (use Ctrl+C to stop)
while true
do
  echo "This loops forever"
  sleep 1    # Wait 1 second
done
```