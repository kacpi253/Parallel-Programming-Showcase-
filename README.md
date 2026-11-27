<div align="center">
  <h1>🚀 Parallel Programming & Concurrency Showcase</h1>
  <p><i>A portfolio collection of low-level OS mechanics and multithreading in C and Java.</i></p>
</div>

---

## 📖 About The Project

This repository contains a collection of projects and exercises demonstrating my understanding of parallel programming, multithreading, and low-level operating system concepts. It spans from native **C concurrency** using processes and POSIX threads, to higher-level **Java concurrency** utilities like Executors and the ForkJoin framework.

## 🛠️ Technologies & Skills Showcased

* **Languages:** C, Java
* **Libraries/APIs:** POSIX Threads (`pthreads`), Linux System Calls (`fork`, `clone`, `wait`), Java `java.util.concurrent` (Executors, ForkJoinPool, Callables, Futures).
* **Core Concepts:** Concurrency, Multithreading, Process Isolation, Shared Memory, Mutexes, Synchronization, Workload Decomposition, Performance Profiling.

---

## 📂 Repository Structure

### 1️⃣ Process Basics (C)
**Directory:** `01_Process_Basics`
* Introduction to compiling, linking, and managing simple C programs.
* Understanding the compilation pipeline and basic execution timing.

### 2️⃣ Process Creation: Fork and Clone (C)
**Directory:** `02_Process_Creation_Fork_Clone`
* Creating processes using `fork()`.
* Low-level process creation using the Linux `clone()` system call.
* Managing custom thread stacks and understanding shared memory space between parent and child processes.

### 3️⃣ POSIX Threads Basics (C)
**Directory:** `03_POSIX_Threads_Basics`
* Creating and managing threads using the POSIX Threads (`pthreads`) library.
* Passing arguments to threads safely and configuring thread attributes.
* Handling thread termination and signaling (`pthread_kill`).

### 4️⃣ Thread Synchronization & Mutexes (C)
**Directory:** `04_Thread_Synchronization_Mutex`
* Solving the critical section problem using `pthread_mutex_t`.
* Simulating real-world concurrency problems (e.g., the "Pub Simulation").
* Preventing race conditions.

### 5️⃣ Parallel Computing Integration (C)
**Directory:** `05_Parallel_Integration_Pthreads`
* Applying multithreading to mathematical problems (numerical integration).
* Implementing **loop decomposition** and **domain decomposition**.
* Performance measurement and analyzing speedup relative to thread count.

### 6️⃣ Image Histogram Concurrency (Java)
**Directory:** `06_Java_Image_Histogram_Concurrency`
* Multithreading in Java using both `Thread` inheritance and the `Runnable` interface.
* Implementing different workload distribution strategies for parallel histogram generation:
  * Block decomposition.
  * Row-based cyclic decomposition.
  * 2D Block decomposition using tile-based thread ID allocation.

### 7️⃣ Java Executors and ForkJoin (Java)
**Directory:** `07_Java_Executors_and_ForkJoin`
* **ExecutorService**: Managing thread pools and submitting `Callable` tasks.
* **Future**: Retrieving results from asynchronous computations.
* **ForkJoin Framework**: Implementing recursive divide-and-conquer algorithms.