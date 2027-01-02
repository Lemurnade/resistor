# Resistor

This is a TUI program designed to let you practice on reading resistor values. Isn't that fun?

![Demo screenshot](assets/preview.png)
## Features

* You can practice reading 4-band resistor values.
* You can practice reading 5-band resistor values.
* Runs on Linux primarily.
* Fully made by a human.

## Installation

### From Source
```bash
git clone https://github.com/Lemurnade/resistor
cd resistor
g++ -O2 -Wall -Wextra Resistor.cpp -o Resistor
chmod +x ./Resistor
```

## Usage

Start the application (within `resistor/`) by running:
```bash
./Resistor
```

## ⌨Keybindings

| Key | Action |
| :--- | :--- |
| `↑` | Move up a parameter |
| `↓` / `j` | Move down a parameter |
| `Enter` | Submit |
| `→` / `Scroll-Up` | Increase value |
| `←` / `Scroll-Down` | Decrease value |
| `q` / `Ctrl+C` | Quit |


## Contributing

You cannot contribute to this.


## License

This project is licensed under the MIT License.
