<div align="center">

# 🚗 Vehicle Renting System

**A modular, console-based fleet & rental management solution engineered in C.**

![Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20macOS%20%7C%20Linux-lightgrey?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Active-success?style=for-the-badge)

</div>

---

## 👥 Group Information (Group 1)

This project was collaboratively designed, developed, and integrated by **Group 1**:

| Student ID | Name | Assigned Module & Responsibility |
| :--- | :--- | :--- |
| `253-35-748` | **Abdullha Sikder Shimul** | System Architecture, Core Menu (`main1.c`), Header (`system1.h`) & Git Integration |
| `253-35-052` | **Riditha Rahman** *(Full Name)* | Rental Booking, Return & Billing Logic (`rental.c`) |
| `253-35-543` | **Shoab Rahman Tasin** *(Full Name)* | Vehicle Management & Supporting Utilities (`vehicle1.c`, `tasinbuilding.c`) |

---

## 📌 Project Overview

**Vehicle Renting System** is a structured C application designed to streamline vehicle inventory tracking, rental booking workflows, and customer billing through an interactive command-line interface. Built with a multi-file modular architecture, the codebase separates core logic, vehicle operations, and rental transactions for clean maintainability.

---

## ✨ Key Highlights

* **Fleet Management:** Add, view, update, and monitor available vehicles in real time.
* **Rental Processing:** Automated booking, availability validation, and return handling.
* **Modular Architecture:** Separated header (`.h`) and source (`.c`) files for scalable team collaboration.
* **Cross-Platform Compatibility:** Compiles cleanly on macOS (`clang`/`gcc`), Linux (`gcc`), and Windows (`MinGW`).

---

## 🗂️ System Architecture

```text
Vehicle-Renting-System_G1/
├── system1.h         # Shared structures, macros, and function prototypes
├── main1.c           # Application entry point & primary navigation menu
├── vehicle1.c        # Vehicle inventory & fleet management logic
├── rental.c          # Booking, return, and rental calculation operations
└── tasinbuilding.c   # Extended system utilities & supporting modules
