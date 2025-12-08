use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

fn main() {
    let path = Path::new("src/day7.data");
    let file = File::open(&path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);
    
    let mut n_split = 0;
    let mut rays: Vec<u64> = Vec::new();
    for line in reader.lines() {
        let line = line.expect("Error while reading line");
        if rays.len() == 0 { rays.resize(line.len(), 0) }
        for i in 0..line.len() {
            let chr = line.chars().nth(i).expect("Error while reading character");
            if chr == 'S' {
                rays[i] = 1;
            } else if chr == '^' && rays[i] > 0 {
                rays[i-1] += rays[i];
                rays[i+1] += rays[i];
                rays[i] = 0;
                n_split += 1;
            }
        }
    }

    println!("Number of tachyon splits: {}", n_split);
    println!("Nuber of timelines: {}", rays.iter().sum::<u64>());
}