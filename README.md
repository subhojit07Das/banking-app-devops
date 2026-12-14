# Banking App (C++)

A command-line bank management system written in C++17. It is also a DevOps practice project: the goal is to build, test, containerize and automate it with CI.

**Status:** work in progress. The core app, CMake build and unit tests work. Docker and CI are still being set up.

## Features

- Create an account (name validation, initial deposit)
- Display account details by account number
- Log in to an account and:
  - Deposit money
  - Withdraw money (declined if the balance is insufficient)
  - View the full transaction history
  - View only unsuccessful (failed or declined) transactions
- Strict input validation (rejects values like `12abc`, handles Ctrl+D / EOF cleanly)

## Project structure

```
banking-app-devops/
├── .github/
│   └── workflows/
│       └── ci.yml        # CI pipeline (in progress)
├── CMakeLists.txt        # build configuration
├── Dockerfile            # container build (in progress)
├── README.md
├── src/
│   ├── account.h         # BankAccount class declaration
│   ├── account.cpp       # BankAccount implementation
│   └── main.cpp          # menus and user input
└── tests/
    └── test_bank.cpp     # GoogleTest unit tests
```

## Requirements

- A C++17 compiler (`g++` 9 or newer)
- CMake 3.14 or newer
- Git
- Internet access on the first build (GoogleTest is downloaded by CMake)

On Ubuntu/Debian:

```bash
sudo apt install build-essential cmake git
```

There is no separate dependency file. `CMakeLists.txt` downloads GoogleTest (pinned to v1.14.0) automatically.

## Build and run

Quick build with g++:

```bash
g++ -Wall -Wextra -std=c++17 src/main.cpp src/account.cpp -Isrc -o bank_app
./bank_app
```

Build with CMake:

```bash
mkdir -p build && cd build
cmake ..
make
./bank_app
```

## Run the tests

Tests use [GoogleTest](https://github.com/google/googletest) and are built together with the app.

```bash
cd build
ctest --output-on-failure
```

Or run the test binary directly:

```bash
./test_bank
```

Currently covered (14 tests): initial balance, negative initial balance, deposit, withdrawal, withdrawing the exact balance, insufficient balance, negative and zero deposits, negative and zero withdrawals, multiple deposits, mixed deposit and withdrawal, failed withdrawal after a successful one, and unique account numbers.

## Design notes

- Amounts are stored as `double`. Output is formatted to 2 decimal places.
- Every deposit and withdrawal attempt is recorded, including failed and declined ones, with the resulting balance and a timestamp.
- All input is read line by line with `getline` and parsed with `stod` / `stol`, so partial input such as `200abc` is rejected instead of silently truncated.
- Data is kept in memory only. Everything is lost when the program exits.

## Known limitations

- No persistence (no file or database storage)
- No authentication: anyone with an account number can log in
- `double` is used for money, which is fine for learning but not for real banking (production systems use integer minor units such as paise or cents)
- Amounts with more than 2 decimal places are accepted and not yet rounded

## Roadmap

- [x] Core account features
- [x] Split code into `account.h` / `account.cpp` / `main.cpp`
- [x] CMake setup (app, tests, GoogleTest via FetchContent, ctest)
- [ ] Complete GoogleTest unit tests (account details and transaction history)
- [ ] CI pipeline (build and test on every push)
- [ ] Dockerfile (build and run in a container)
- [ ] `Bank` class to manage accounts
- [ ] Round money to 2 decimals on input
- [ ] Optional: PIN login, file persistence, interest and loans

## License

Not decided yet.