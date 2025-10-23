# Philosophers (42)

> Dining Philosophers problem implemented in **C** using **POSIX threads** and **mutexes**. The goal is to simulate philosophers who alternate between thinking, eating, and sleeping while avoiding deadlocks and respecting timing constraints.

---

## 🎯 Objective

Simulate a concurrent system where each philosopher needs two forks to eat. The program must:

* Create one thread per philosopher
* Protect shared resources with mutexes
* Respect precise timing (die / eat / sleep)
* Avoid data races and undefined behavior

---

## ✨ Features

* One **thread** per philosopher
* **Mutex-protected** forks
* Accurate **timing** management (millisecond precision)
* **Logging** of state changes (take fork, eat, sleep, think, die)
* Optional meal limit (if the subject's 5th argument is provided)

---

## 🔧 Build

Compile with the provided Makefile:

```bash
make        # build
make clean  # remove object files
make fclean # remove objects + binary
make re     # rebuild
```

---

## ▶️ Usage

Run the program with the standard 42 parameters:

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

**Example:**

```bash
./philo 5 800 200 200
./philo 5 800 200 200 7
```

* `number_of_philosophers` (> 0)
* `time_to_die` (ms)
* `time_to_eat` (ms)
* `time_to_sleep` (ms)
* `[number_of_times_each_philosopher_must_eat]` (optional)

The program prints each philosopher's actions with timestamps.

---

## 🗂️ Project structure

```
Philosophers/
├─ Makefile
├─ README.md
├─ philosopher.h
└─ src/
```

---

## 🧠 Implementation notes (fact-based)

* Threads represent philosophers; each fork is protected by a **mutex**
* A shared clock (or timestamp function) is used for **precise timing**
* Printing is serialized to avoid interleaved logs
* All allocated resources (threads, mutexes) are **cleaned up** on exit

---

## ✅ Quick checks

* Non-numeric or negative inputs → error
* Zero philosophers → error
* `usleep`/timing calibrated to prevent starvation

---

## 👤 Author

* Swann — @xSwann
