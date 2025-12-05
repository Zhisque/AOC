use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

fn get_val_if_valid(rolls: &Vec<Vec<bool>>, x: i32, y: i32) -> bool {
    if x >= 0 && y >= 0 && x < rolls.len() as i32 && y < rolls[0].len() as i32 {
        let x: usize = x as usize;
        let y: usize = y as usize;
        return rolls[x][y];
    }
    return false;
}

fn stencil(rolls: &Vec<Vec<bool>>, x: usize, y: usize) -> bool {
    if rolls.len() < 1 || rolls[1].len() < 1 { return false; }
    let x: i32 = x as i32;
    let y: i32 = y as i32;
    if !get_val_if_valid(rolls, x, y) { return false; }

    let mut val: i32 = 0;
    if get_val_if_valid(rolls, x-1, y-1) { val += 1; }
    if get_val_if_valid(rolls, x-1, y) { val += 1; }
    if get_val_if_valid(rolls, x-1, y+1) { val += 1; }

    if get_val_if_valid(rolls, x, y-1) { val += 1; }
    if get_val_if_valid(rolls, x, y+1) { val += 1; }

    if get_val_if_valid(rolls, x+1, y-1) { val += 1; }
    if get_val_if_valid(rolls, x+1, y) { val += 1; }
    if get_val_if_valid(rolls, x+1, y+1) { val += 1; }

    val < 4
}

fn _print_mat(mat: &Vec<Vec<bool>>) {
    for line in mat {
        for elem in line {
            print!("{} ", *elem as i32);
        }
        print!("\n");
    }
}

fn main() {
    let path = Path::new("src/day4.data");
    let file = File::open(&path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut rolls: Vec<Vec<bool>> = Vec::new();
    let mut check: Vec<Vec<bool>> = Vec::new();
    for (_n_line, line) in reader.lines().enumerate() {
        let line = line.expect("Error while reading line");
        let mut roll_line: Vec<bool> = Vec::new();
        for chr in line.chars() {
            roll_line.push(chr == '@');
        }
        rolls.push(roll_line);
    }

    let mut total = 0;

    loop {
        let mut local_tot = 0;
        for line in 0..rolls.len() {
            let mut check_line: Vec<bool> = Vec::new();
            for column in 0..rolls[0].len() {
                if stencil(&rolls, line as usize, column as usize) { 
                    local_tot += 1; 
                    check_line.push(false);
                }
                else { 
                    check_line.push(rolls[line][column]);
                }
            }
            check.push(check_line);
        }

        total += local_tot;
        println!("New accessible rolls : {}", local_tot);
        if local_tot < 1 {
            break;
        } else {
            std::mem::swap(&mut rolls, &mut check);
            /*print_mat(&rolls);
            println!();
            print_mat(&check);
            println!("===================");*/
            check.clear();
        }
    }
    
    println!("Total accessible rolls : {}", total);
}