# hue_object

A lightweight C++ Python extension implementing a custom `Hue` type.

## Installation

Requires a C++17-compatible compiler. Clone the repository and install via `pip`:

```bash
git clone https://github.com/pretzlchaotl/hue_object.git
cd hue_object
pip install .
```
If you're using an android app like Pydroid, you may have to use:
```
pip install https://github.com/pretzlchaotl/hue_object/archive/refs/heads/main.zip --no-build-isolation
```

## Usage

```python
from huecore import hue

p = hue('r')
q = hue('y')
print(f"\n{p = !s}\n{q = !s}\n{p * q = !s}\n{repr(p*q) = !s}")

output:
p = r
q = y
p * q = m
repr(p*q) = hue(5.000000)


```
