# Banking App (C++)

A command-line bank management system written in C++17. It is also a DevOps practice project: the app is built with CMake, tested with GoogleTest, checked by GitHub Actions CI, and packaged as a small Docker image.

**Status:** work in progress. The core app, PIN login, CMake build, unit tests, CI, Docker image and automatic image publishing are done. Logging and monitoring are next.

## Features

- Create an account (name validation, initial deposit)
- Set a 4-digit PIN after the account is created (entered twice to confirm), like activating a new ATM card
- Display account details by account number
- Log in with the account number and PIN (3 attempts per login), then:
  - Deposit money
  - Withdraw money (declined if the balance is insufficient)
  - View the full transaction history
  - View only unsuccessful (failed or declined) transactions
- Strict input validation (rejects values like `12abc`, handles Ctrl+D / EOF cleanly)

## Run it with Docker (quickest way)

No compiler or CMake needed. The image is published on Docker Hub:

```bash
docker run --rm -it subhojit07das/bank-app:1.1.0
```

Build the image yourself from this repo:

```bash
docker build -t bank-app .
docker run --rm -it bank-app
```

The Dockerfile uses a **multi-stage build**: the first stage installs the compiler and CMake and builds the app, and the second stage copies only the finished `bank_app` into a clean Ubuntu image. This reduced the image from 842 MB to 118 MB on disk (227 MB to 29.8 MB compressed).

## Project structure

```
banking-app-devops/
├── .github/
│   └── workflows/
│       └── ci.yml        # CI: build and test, build the Docker image, publish it from main
├── CMakeLists.txt        # build configuration
├── Dockerfile            # multi-stage container build
├── README.md
├── src/
│   ├── account.h         # BankAccount class declaration
│   ├── account.cpp       # BankAccount implementation
│   └── main.cpp          # menus and user input
└── tests/
    └── test_bank.cpp     # GoogleTest unit tests
```

## Requirements (to build without Docker)

- A C++17 compiler (`g++` 9 or newer)
- CMake 3.14 or newer
- Internet access on the first build (GoogleTest is downloaded by CMake)

On Ubuntu/Debian:

```bash
sudo apt install build-essential cmake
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

There are 31 tests. They cover:

- Account basics: initial balance (including zero and negative), holder name, unique and increasing account numbers
- Deposits and withdrawals: normal cases, exact balance, insufficient balance, zero and negative amounts, multiple operations
- Transaction history: empty for a new account, successful and unsuccessful transactions recorded with the right type and status, correct order, and the balance after each transaction
- PIN rules: a new account has no PIN, valid PINs are accepted, wrong length and non-digit PINs are rejected, a second PIN cannot replace the first, and `checkPin` rejects every attempt while no PIN is set

## CI pipeline

GitHub Actions runs on every push and pull request, with three jobs:

1. **build-and-test**: configures with CMake, builds, and runs all tests with `ctest`.
2. **docker-build**: builds the Docker image, so a broken Dockerfile is caught early.
3. **publish-image**: after the first two pass, pushes the image to Docker Hub tagged `latest` and with the commit ID. It runs only for pushes to `main`.

Numbered versions such as `1.1.0` are pushed by hand and matched with a Git tag.

## Design notes

- Amounts are stored as `double`. Output is formatted to 2 decimal places.
- Every deposit and withdrawal attempt is recorded, including failed and declined ones, with the resulting balance and a timestamp.
- All input is read line by line with `getline`. Amounts are parsed with `stod` and account numbers with `stol`, so partial input such as `200abc` is rejected instead of silently truncated.
- Data is kept in memory only. Everything is lost when the program exits.
- A new account has no PIN. `BankAccount` tracks this with a `pinSet` flag, and `setPin` refuses a second PIN, a PIN that is not exactly 4 digits, or any non-digit character. The PIN is stored as text so leading zeros are kept (`0042`).

## Known limitations

- No persistence (no file or database storage)
- The PIN is stored as plain text in memory. It is not hashed, so this is a learning feature, not real security
- Anyone who knows an account number can set its first PIN (a real bank verifies identity at that step)
- The 3-attempt limit applies to one login attempt, and choosing login again starts a new count
- There is no PIN change or reset yet
- `double` is used for money, which is fine for learning but not for real banking (production systems use integer minor units such as paise or cents)
- Amounts with more than 2 decimal places are accepted and not yet rounded

## Roadmap

- [x] Core account features
- [x] Split code into `account.h` / `account.cpp` / `main.cpp`
- [x] CMake setup (app, tests, GoogleTest via FetchContent, ctest)
- [x] GoogleTest unit tests (account details and transaction history)
- [x] CI pipeline (build and test on every push)
- [x] Dockerfile with multi-stage build
- [x] Image published to Docker Hub (manual push)
- [x] Publish the image automatically from CI
- [x] PIN setup and PIN login with a 3-attempt limit
- [ ] Store the PIN as a hash instead of plain text
- [ ] PIN reset (verify the old PIN first)
- [ ] Logging and monitoring
- [ ] `Bank` class to manage accounts
- [ ] Round money to 2 decimals on input
- [ ] Optional: file persistence, interest and loans

## License

Not decided yet.