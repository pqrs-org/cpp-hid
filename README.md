[![Build Status](https://github.com/pqrs-org/cpp-hid/workflows/CI/badge.svg)](https://github.com/pqrs-org/cpp-hid/actions)
[![License](https://img.shields.io/badge/license-Boost%20Software%20License-blue.svg)](https://github.com/pqrs-org/cpp-hid/blob/main/LICENSE.md)

# cpp-hid

HID type definitions and HID report descriptor parser.

## Requirements

cpp-hid depends the following classes.

-   [type_safe](https://github.com/foonathan/type_safe)
-   [pqrs::hash](https://github.com/pqrs-org/cpp-hash)
-   [pqrs::json](https://github.com/pqrs-org/cpp-json)

## Install

Copy `include/pqrs` and `vendor/vendor/include` directories into your include directory.

## Refreshing vendored dependencies

Run the following command from the repository root.

```shell
make -C vendor update
```
