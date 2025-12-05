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

    let mut count = 0;
    let mut is_range_state = true; 
    let mut ranges: Vec<(u64, u64)> = Vec::new();
    for line in reader.lines() {
        let line = line.expect("Error while reading a line");
        if line.len() == 0 { is_range_state = false; continue; }

        let nums: Vec<&str> = line.split('-').collect();
        let num1 = nums[0]
            .parse::<u64>()
            .expect("Couldn't parse value");

        if is_range_state {
            let num2 = nums[1]
                .parse::<u64>()
                .expect("Couldn't parse value");
            ranges.push((num1, num2));
            //println!("{} {}", num1, num2);
        } else {
            for range in &ranges {
                if in_range(num1, *range) {
                    count += 1;
                    break;
                }
            }
        }
    }

    println!("Number of fresh elements: {}", count)

}