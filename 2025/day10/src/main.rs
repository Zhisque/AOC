use core::panic;
use std::path::Path;
use std::fs::File;
use std::io::{self, BufRead};

fn parse_line(line: String) -> (u16, Vec<u16>, Vec<u32>){
    let mut expected_lights: u16 = 0;
    let mut buttons: Vec<u16> = Vec::new();
    let mut jolts: Vec<u32> = Vec::new();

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
                    ',' => { jolts.push(pending_number); pending_number = 0 },
                    '}' => { jolts.push(pending_number); break; },
                    _ => panic!("Unrecognised token: {}", char)
            }, _ => panic!("Machine state doesn't exist")
        }
    }
    (expected_lights, buttons, jolts)
}

fn main() {
    let path = Path::new("src/day10.data");
    let file = File::open(path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut total_presses = 0;
    for line in reader.lines() {
        let line = line.expect("Error while reading line");
        let (expected_lights, buttons, _jolts) = parse_line(line);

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

        let min_mask = valid_masks.iter()
            .min_by_key(|ø| ø.count_ones())
            .expect("Couldn't find minimum value");
        total_presses += min_mask.count_ones();
    }
    println!("Fewest number of presses: {}", total_presses);
}
