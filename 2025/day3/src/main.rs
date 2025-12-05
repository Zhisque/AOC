use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

const N_NUMBERS: usize = 12;

fn main() {
    let path = Path::new("src/day3.data");
    let file = File::open(&path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut output_joltage: u64 = 0;
    for (_n_line, line) in reader.lines().enumerate() {
        let line: String = line.expect("Error while reading a line");
        let mut jolts: Vec<i32> = Vec::new();
        for char in line.chars() {
            jolts.push((char as u8 - b'0') as i32);
        }

        let mut bank_joltage: u64 = 0;
        let mut start = 0;
        let mut end = jolts.len() - N_NUMBERS + 1;
        for _ in 0..(N_NUMBERS) {
            let mut max = 0;
            let mut i_max = 0;
            for i in start..end {
                if jolts[i] > max {
                    max = jolts[i];
                    i_max = i;
                }
            }
            bank_joltage = 10 * bank_joltage + max as u64;
            start = i_max + 1;
            end += 1;
        }

        output_joltage += bank_joltage;
    }
    println!("Output joltage: {}", output_joltage);
}