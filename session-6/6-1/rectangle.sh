#!/bin/bash

read -p "Enter length: " length
read -p "Enter width: " width

area=$((length * width))
perimeter=$((2 * (length + width)))

echo "Area: $area"
echo "Perimeter: $perimeter"