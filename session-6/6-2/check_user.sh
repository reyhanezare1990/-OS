#!/bin/bash

read -p "Enter username: " username

if id -- "$username" > /dev/null 2>&1
then
    echo "User exists."
else
    echo "User not found."
fi