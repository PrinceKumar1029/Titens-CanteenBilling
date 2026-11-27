# Smart Canteen Billing System

> **1st-Semester B.Tech C Programming Lab Mini Project**

---

## 1. Project Title & Problem Statement

**Title:** Smart Canteen Billing System

**Problem Statement:**  
Manual paper billing in a college canteen is slow during breaks and prone to calculation mistakes. This project provides a simple menu-driven C program to display canteen items, take orders, track a cart, apply a **10% student discount** on orders above **Rs. 150**, add **5% GST**, and print an itemized receipt with a random **4-digit token number**.

---

## 2. Team Details

| Field | Details |
| :--- | :--- |
| **Batch Number** | `Batch 58` |
| **Team Name** | `Team Titens` |

| Member & Assigned Function | Student Name | SAP ID |
| :--- | :--- | :--- |
| **Member 1** — `showMenu()`,`takeOrder()`  | `Prince Kumar` | `590040122` |
| **Member 2** — `generateBill()` | `Member 2 Ritesh Gupta` | `590042797` |

---

## 3. Objectives & Key Features

- **5-Option Main Menu:** `1. View Menu`, `2. Order Items`, `3. View Cart`, `4. Generate Bill & Receipt`, `0. Exit`.
- **6 Preloaded Canteen Items:** Realistic campus prices from Rs. 15.00 to Rs. 80.00.
- **Basic Input Checks:** Handles invalid menu choices (`< 0` or `> 4`), invalid item IDs (`< 1` or `> 6`), zero/negative quantities (`<= 0`), and empty-cart billing.
- **Automatic Billing:** Applies 10% student discount when gross total `> Rs. 150`, calculates 5% GST, generates a 4-digit token (`1000–9999`), prints the receipt, and resets the cart.

---

## 4. C Programming Concepts Used

| C Concept | Where It Is Used in `canteen_billing.c` |
| :--- | :--- |
| **Structure (`struct`)** | `struct Item` stores `id`, `name[30]`, `price`, and `qty`. |
| **Array of Structures** | `struct Item menu[6]` initialized directly in `main()`. |
| **Functions** | Split across 3 functions: `showMenu()`, `takeOrder()`, and `generateBill()`. |
| **Loops (`do-while`, `while`, `for`)** | `do-while` runs the main menu; `while (1)` takes multiple items; `for` iterates over `menu[]`. |
| **Conditionals (`if-else`, `switch-case`)** | `switch-case` handles menu options `0–4`; `if-else` checks valid IDs, quantities, empty cart, and `total > 150`. |
| **Random Numbers (`rand`, `srand`, `time`)** | `srand(time(NULL))` and `(rand() % 9000) + 1000` generate a 4-digit order token. |

---

## 5. Algorithm / Pseudocode

```text
START
  1. Initialize array `menu[6]` of `struct Item` in `main()` with 6 items and `qty = 0`.
  2. Seed random generator using `srand(time(NULL))`.
  3. REPEAT:
       a. Print main menu options (1, 2, 3, 4, 0) and read `choice`.
       b. If `choice < 0` or `choice > 4`, print error and continue.
       c. SWITCH (choice):
            - CASE 1: Call `showMenu(menu, 6)` to display all 6 items.
            - CASE 2: Call `takeOrder(menu, 6)` to read item ID (`1-6`, `0` to go back) and valid `qty > 0`, then update `menu[id - 1].qty`.
            - CASE 3: Loop over `menu[6]` inside `main()` to display ordered items and current total (or empty message).
            - CASE 4: Call `generateBill(menu, 6)`:
                        * If cart is empty, print message and return.
                        * Compute gross `total`. If `total > 150`, `discount = total * 0.10`.
                        * Compute `gst = (total - discount) * 0.05` and `finalAmount = (total - discount) + gst`.
                        * Generate 4-digit `token = (rand() % 9000) + 1000`.
                        * Print receipt and reset `menu[i].qty = 0`.
            - CASE 0: Print goodbye message.
     UNTIL choice == 0
STOP
```

*(See [`flowchart.md`](flowchart.md) for the Mermaid flowchart.)*

---

## 6. Compilation & Execution Instructions

### Windows
```bash
gcc canteen_billing.c -o canteen_billing.exe
canteen_billing.exe
```

### Linux / macOS
```bash
gcc canteen_billing.c -o canteen_billing
./canteen_billing
```

---

## 7. Sample Test Cases

### Menu Reference
| ID | Item Name | Price (Rs.) |
| :---: | :--- | :---: |
| 1 | Masala Chai | 15.00 |
| 2 | Samosa | 20.00 |
| 3 | Cold Coffee | 45.00 |
| 4 | Veg Sandwich | 50.00 |
| 5 | Masala Dosa | 60.00 |
| 6 | Paneer Roll | 80.00 |

### Test Cases Table

| Test ID | Test Case | Input Sequence | Expected Output | Observed Actual Output |
| :---: | :--- | :--- | :--- | :--- |
| **TC-01** | Normal multi-item order (`> Rs. 150`) | `1`, `2`, `1` (qty `2`), `4` (qty `2`), `6` (qty `1`), `0`, `3`, `4`, `0` | Gross `210.00`, 10% Discount `21.00`, GST `9.45`, Final `Rs. 198.45` + 4-digit token | Gross `210.00`, Discount `21.00`, GST `9.45`, Final `Rs. 198.45`, Token `#3758` |
| **TC-02** | Boundary at `Rs. 150` (No discount) | `2`, `4` (Veg Sandwich, qty `3`), `0`, `4`, `0` | Gross `150.00`, Discount `0.00`, GST `7.50`, Final `Rs. 157.50` | Gross `150.00`, Discount `0.00`, GST `7.50`, Final `Rs. 157.50` |
| **TC-03** | Above `Rs. 150` (`Rs. 155` -> Discount) | `2`, `1` (qty `1`), `5` (qty `1`), `6` (qty `1`), `0`, `4`, `0` | Gross `155.00`, Discount `15.50`, GST `6.97`, Final `Rs. 146.48` | Gross `155.00`, Discount `15.50`, GST `6.97`, Final `Rs. 146.48` |
| **TC-04** | Invalid inputs & empty cart | `9`, `4`, `2`, `8`, `2` (qty `0`), `2` (qty `1`), `0`, `4`, `0` | Rejects choice `9`, blocks empty-cart bill `4`, rejects ID `8` & qty `0`, bills `1 x Samosa` = `Rs. 21.00` | Printed errors for choice `9`, empty cart, ID `8`, qty `0`; final bill `Rs. 21.00` |

### Sample Actual Receipt Output (TC-01)

```text
================ RECEIPT ================
Token No: #3758
Item            Qty   Price   Subtotal
-----------------------------------------
Masala Chai     2     15.00   30.00
Veg Sandwich    2     50.00   100.00
Paneer Roll     1     80.00   80.00
-----------------------------------------
Gross Total      : Rs. 210.00
Discount (10%)   : Rs. 21.00
GST (5%)         : Rs. 9.45
Final Payable    : Rs. 198.45
=========================================
```
