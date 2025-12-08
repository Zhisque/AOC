use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

fn part1() {
    let path = Path::new("src/day6.data");
    let file = File::open(&path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut vals: Vec<Vec<u32>> = Vec::new();
    let mut operators: Vec<bool> = Vec::new();
    for line in reader.lines() {
        let line = line.expect("Error while reading a line");
        let mut tokens = line.split_whitespace();

        let first_token = tokens.next().expect("Error while tokenizing");
        if first_token == "+" || first_token == "*" {
            operators.push(first_token == "*");
            for token in tokens {
                operators.push(token == "*");
            }
            println!("Last line read");
        } else {
            let mut line_vals: Vec<u32> = Vec::new();
            line_vals.push(first_token.parse::<u32>().expect("Couldn't parse value"));
            for token in tokens {
                line_vals.push(token.parse::<u32>().expect("Couldn't parse value"));
            }
            vals.push(line_vals);
            println!("Line {} read", vals.len());
        }
    }

    let mut total = 0;
    for column_i in 0..operators.len() {
        let mut answer = operators[column_i] as u64;
        for line_i in 0..vals.len() {
            if operators[column_i] {
                answer *= vals[line_i][column_i] as u64;
            } else {
                answer += vals[line_i][column_i] as u64;
            }
        }
        total += answer;
    }

    println!("Grand total for part 1: {}", total);
}

fn part2() {
    let path = Path::new("src/day6.data");
    let file = File::open(&path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut lines: Vec<String> = Vec::new();
    for line in reader.lines() {
        lines.push(line.expect("Error while reading line"));
    }

    let mut total: u64 = 0;
    let mut column_i = 0;
    while column_i < lines[0].len() {
        let operator = lines[lines.len()-1].chars().nth(column_i).expect("Couldn't read character") == '*';
        let mut answer = operator as u64;
        loop {
            if column_i >= lines[0].len() { break; }
            if column_i+1 < lines[0].len() && !lines[lines.len()-1].chars().nth(column_i+1).expect("Couldn't read character").is_whitespace() { break; }
            let mut num = 0;
            for line_i in 0..lines.len()-1 {
                let chr = lines[line_i].chars().nth(column_i).expect("Couldn't read character");
                if chr.is_digit(10) { num = num * 10 + chr.to_digit(10).expect("Couldn't parse digit"); }
            }

            if operator {
                answer *= num as u64;
            } else {
                answer += num as u64;
            }
            column_i += 1;
        }
        total += answer;
        column_i += 1;
    }

    println!("Grand total for part 2: {}", total);
}

fn main() {
    part1();
    part2();
}