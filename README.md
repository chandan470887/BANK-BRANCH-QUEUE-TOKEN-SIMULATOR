# Project P210: Bank Branch Queue Token Simulator

## Project details
- Course: Object Oriented Programming Lab
- Language: Standard C++
- Project ID: P210
- Project type: Console-based application

## Problem statement
Simulate a bank queue in which customers take tokens for Deposit, Withdrawal or Enquiry. The counter calls customers in First In First Out (FIFO) order. The application displays waiting time and handles full/empty queue conditions.

## OOP concepts implemented
1. **Class template:** `TokenQueue<T>` provides a reusable queue.
2. **Dynamic memory allocation:** The queue creates its array using `new T[]`.
3. **Destructor:** `delete[]` releases the allocated memory.
4. **Exception handling:** `overflow_error`, `underflow_error` and input validation exceptions are handled.
5. **Classes and objects:** `Token`, `TokenQueue<T>` and `Counter`.
6. **FIFO queue:** The first token issued is the first token called.
7. **Waiting-time calculation:** `currentTime - arrivalTime`.

## Functionalities
- Issue tokens for Deposit, Withdrawal and Enquiry.
- Call the next token in FIFO order.
- Display all waiting tokens.
- Display bank status and total customers served.
- Show waiting time for every called token.
- Reject a new token when the queue is full.
- Show an exception message when the queue is empty.

## Queue and time assumptions
- Maximum waiting queue capacity is 10 tokens.
- Time is simulated in minutes; it is not a live clock.
- Each token-issuing event advances simulated time by one minute.
- Counter service durations: Deposit = 3 minutes, Withdrawal = 4 minutes, Enquiry = 2 minutes.
- Waiting time is calculated when a token is called.

These assumptions make waiting time demonstrable in a console project and are stated explicitly for evaluation.

## How to run in VS Code / Windows
1. Extract the ZIP file.
2. Open the extracted `P210_Bank_Branch_Queue_Token_Simulator` folder in VS Code.
3. Open Terminal > New Terminal.
4. Compile:

   `g++ main.cpp -o P210.exe`

5. Run in PowerShell:

   `.\P210.exe`

If `g++` is not recognised, install a C++ compiler such as MinGW-w64 and add its `bin` folder to PATH.

## Suggested demonstration
1. Issue a Deposit token.
2. Issue a Withdrawal token.
3. Issue an Enquiry token.
4. Display the waiting queue.
5. Call the next token three times and show the waiting times.
6. Try calling once more to demonstrate the empty-queue exception.
7. Exit to demonstrate destructor execution.

## Files
- `main.cpp` - complete source code.
- `README.md` - project explanation and run instructions.
- `Project_Report.txt` - concise report for submission.
- `Sample_Output.txt` - sample demonstration flow.
