use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

enum Direction { Left, Right, }

fn str_to_dirval(line: String) -> (Direction, Result<i32, String>) {
    let dir = match line.chars().next() {
        Some('L') => Direction::Left,
        Some('R') => Direction::Right,
        _ => panic!("Invalid direction"),
    };
    let val_opt = line[1..(line.len())].trim().parse::<i32>();

    return (dir, val_opt.map_err(|e| e.to_string()))
}

fn main() {
    let path = Path::new("src/day1.data");
    let file = File::open(&path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut dial = 50;
    let mut num = 0;
    let mut num2 = 0;

    for (_n_line, line) in reader.lines().enumerate() {
        let line = line.expect("Error while reading a line");
        //println!("Ligne {}: {} ", n_line + 1, line);
        let (dir, result) = str_to_dirval(line);
        let no_click = dial == 0;
        
        let val = match result {
            Ok(v) => v,
            Err(e) => {
                println!("Error parsing value: {}", e);
                continue;
            }
        };

        match dir {
            Direction::Left => dial -= val,
            Direction::Right => dial += val,
        };
        
        //println!("  Dial 'position': {}", dial);

        let mut add = 0;

        if dial >= 100 {
            add = dial / 100;
            dial = dial % 100;
        } else if dial <= 0 {
            add = 1 - dial / 100;
            if no_click { add -= 1; }
            dial = dial % 100;
        }

        if dial < 0 {
            dial += 100;
        }

        if add > 0 {
            //println!("  Ding {} !", add);
            num2 += add;
        }
        
        //println!("  Dial position: {}", dial);

        if dial == 0 {
            num += 1;
        }
    }

    println!("Final dial position: {}", dial);
    println!("Number of times dial hit 0: {}", num);
    println!("Number of times dial crossed 0: {}", num2);
}