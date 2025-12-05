use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

fn in_range(val: u64, range: (u64, u64)) -> bool {
    val >= range.0 && val <= range.1
}

fn main() {
    let path = Path::new("src/day5.data");
    let file = File::open(&path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut is_range_state = true;

    let mut ranges: Vec<(u64, u64)> = Vec::new();
    let mut fresh: Vec<u64> = Vec::new();
    for line in reader.lines() {
        let line = line.expect("Error while reading a line");
        if line.len() == 0 { is_range_state = false; continue; }

        let nums: Vec<&str> = line.split('-').collect();
        let num1 = nums[0]
            .parse::<u64>()
            .expect("Couldn't parse value");

        if is_range_state {
            let mut num2 = nums[1]
                .parse::<u64>()
                .expect("Couldn't parse value");

            let mut index = 0;
            for range in &ranges {
                if (*range).0 >= num1 {
                    break;
                }
                index += 1;
            }

            let is_merge_before = index > 0 && ranges[index-1].1 >= num1;

            while index < ranges.len() && ranges[index].0 <= num2 {
                num2 = if num2 > ranges[index].1 { num2 } else { ranges[index].1 };
                ranges.remove(index);
            }

            if is_merge_before {
                if ranges[index-1].1 < num2 {
                    ranges[index-1].1 = num2;
                }
            } else {
                ranges.insert(index, (num1, num2));
            }
        } else {
            for range in &ranges {
                if in_range(num1, *range) {
                    fresh.push(num1);
                    break;
                }
            }
        }
    }

    println!("Number of fresh elements: {}", fresh.len());

    let mut total = 0;
    for (val1, val2) in &ranges {
        total += *val2 - *val1 + 1;
    }

    println!("Total number of fresh elements: {}", total);
}