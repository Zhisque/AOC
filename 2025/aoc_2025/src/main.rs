use std::env;
use std::path::Path;

mod day1;
mod day2;
mod day3;
mod day4;
mod day5;
mod day6;
mod day7;
mod day8;
mod day9;

fn main() {
    let args: Vec<String> = env::args().collect();
    let day: u8 = args.get(1).expect("Missing parameter for day").parse().expect("Parameter should be an integer");
    let path_str = format!("src/data/day{day}.data");
    let path = Path::new(&path_str);
    match day {
        1 => day1::parts(path),
        2 => day2::parts(path),
        3 => day3::parts(path),
        4 => day4::parts(path),
        5 => day5::parts(path),
        6 => day6::parts(path),
        7 => day7::parts(path),
        8 => day8::parts(path),
        9 => day9::parts(path),
        _ => panic!("Day {day} is not integrated (yet) !")
    }
}
