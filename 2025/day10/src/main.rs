use core::panic;
use std::path::Path;
use std::fs::File;
use std::io::{self, BufRead};

fn parse_line(line: String) -> (u16, Vec<u16>, Vec<u32>){
    let mut expected_lights: u16 = 0;
    let mut buttons: Vec<u16> = Vec::new();
    let mut expected_jolts: Vec<u32> = Vec::new();

    let mut state_machine = 0;
    let mut pending_number: u32 = 0;
    for char in line.chars() {
        match state_machine {
            0 => match char {
                    '[' => state_machine = 1,
                    '(' => state_machine = 2,
                    '{' => state_machine = 3,
                    ' ' => continue,
                    _ => panic!("Unrecognised token: {}", char)
            }, 1 => match char {
                    '.' => pending_number += 1,
                    '#' => { expected_lights += 1 << pending_number; pending_number += 1 },
                    ']' => { state_machine = 0; pending_number = 0},
                    _ => panic!("Unrecognised token: {}", char)
            }, 2 => match char {
                    '0'..='9' => pending_number += 1 << char.to_digit(10).expect("Error while parsing digit"),
                    ',' => continue,
                    ')' => { buttons.push(pending_number as u16); pending_number = 0; state_machine = 0 },
                    _ => panic!("Unrecognised token: {}", char)
            }, 3 => match char {
                    '0'..='9' => pending_number = 10 * pending_number + char.to_digit(10).expect("Error while parsing digit"),
                    ',' => { expected_jolts.push(pending_number); pending_number = 0 },
                    '}' => { expected_jolts.push(pending_number); break; },
                    _ => panic!("Unrecognised token: {}", char)
            }, _ => panic!("Machine state doesn't exist")
        }
    }
    buttons.sort_by_key(|x| x.count_ones());
    (expected_lights, buttons, expected_jolts)
}

fn part1_per_line(expected_lights: u16, buttons: Vec<u16>) -> u32 {
    let mut valid_masks: Vec<i32> = Vec::new();
    for mask in 0..(1 << buttons.len()) {
        let mut lights = 0;
        for (i, button) in buttons.iter().enumerate() {
            if mask & (1 << i) > 0 {
                lights ^= button;
            }
        }
        if lights == expected_lights {
            valid_masks.push(mask);
        }
    }
    valid_masks.iter()
        .min_by_key(|ø| ø.count_ones())
        .expect("Couldn't find minimum value")
        .count_ones()
}

fn solution_score(buttons: &Vec<u16>, expected_jolts: &Vec<u32>, solution: &Vec<u32>) -> u32 {
    let mut jolts: Vec<u32> = vec![0; expected_jolts.len()];
    for i in 0..buttons.len() {
        for j in 0..expected_jolts.len() {
            if buttons[i] & (1 << j) > 0 {
                jolts[j] += solution[i];
            }
        }
    }
    jolts.iter().zip(expected_jolts)
        .map(|(v, e)| e.abs_diff(*v))
        .sum()
}

fn part2_per_line(buttons: Vec<u16>, expected_jolts: Vec<u32>) -> u32 {
    let mut cur_sol: Vec<u32> = vec![0; buttons.len()];
    let mut cur_dist = solution_score(&buttons, &expected_jolts, &cur_sol);
    let mut step = 1;
    while cur_dist > 0 {
        for i in 0..buttons.len() {
            for j in 0..buttons.len() {
                if i == j {
                    let mut her_sol: Vec<u32> = cur_sol.clone();
                    her_sol[i] += step;
                    let her_dist = solution_score(&buttons, &expected_jolts, &her_sol);
                    if cur_dist > her_dist {
                        cur_sol = her_sol;
                        cur_dist = her_dist;
                        step = 0;
                    }

                    if cur_sol[i] >= step {
                        let mut her_sol: Vec<u32> = cur_sol.clone();
                        her_sol[i] -= step;
                        let her_dist = solution_score(&buttons, &expected_jolts, &her_sol);
                        if cur_dist > her_dist {
                            cur_sol = her_sol;
                            cur_dist = her_dist;
                            step = 0;
                        }
                    }
                } else if cur_sol[j] >= step {
                    let mut her_sol: Vec<u32> = cur_sol.clone();
                    her_sol[i] += step;
                    her_sol[j] -= step;
                    let her_dist = solution_score(&buttons, &expected_jolts, &her_sol);
                    if cur_dist >= her_dist {
                        if cur_dist > her_dist { step = 0; }
                        cur_sol = her_sol;
                        cur_dist = her_dist;
                    }
                }
            }
        }
        step += 1;
        cur_dist = solution_score(&buttons, &expected_jolts, &cur_sol);
        println!("{:?} by {}", cur_sol, cur_dist);
    }
    return cur_sol.iter().sum();
}

fn main() {
    let path = Path::new("src/day10.data");
    let file = File::open(path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut total_presses = 0;
    for line in reader.lines() {
        let line = line.expect("Error while reading line");
        let (expected_lights, buttons, expected_jolts) = parse_line(line);
        total_presses += part2_per_line(buttons, expected_jolts);
    }
    println!("Fewest number of presses: {}", total_presses);
}
