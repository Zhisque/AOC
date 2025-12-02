use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

fn parse_until_delimiter_i32(reader: &mut io::BufReader<File>, buf: &mut Vec<u8>, chr: u8) -> i32 {
    let num_bytes = reader.read_until(b'-', &mut buf).expect("Error occurred");
    if num_bytes == 0 { return 0; }
    let mut to_parse = buf.clone();
    buf.clear();
    to_parse.pop();
    String::from_utf8(to_parse)
        .expect("Couldn't parse to a String")
        .parse::<i32>()
        .expect("Couldn't parse to an integer")
}

fn main() {
    let path = Path::new("day2.data");
    let file = File::open(&path).expect("Couldn't open file");
    let mut reader = io::BufReader::new(file);

    let mut buf = vec![];
    loop {
        let val1 = parse_until_delimiter_i32(&mut reader, &mut buf, b'-');
        let val2 = parse_until_delimiter_i32(&mut reader, &mut buf, b',');
        println!("{} - {}", val1, val2);
    }
}