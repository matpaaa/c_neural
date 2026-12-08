#!/bin/bash
for i in {1..20}; do
    echo "graine $i"
    echo n | ./energie $i | grep -E "RMSE|MAE|R2"
done