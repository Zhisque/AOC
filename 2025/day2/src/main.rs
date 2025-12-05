use std::fs::File;
use std::io::{self, BufRead};
use std::path::Path;

fn parse_until_delimiter_u64(reader: &mut io::BufReader<File>, buf: &mut Vec<u8>, chr: u8) -> (u64, u32) {
    let num_bytes = reader.read_until(chr, buf).expect("Error occurred");
    if num_bytes < 2 { return (0, 0); }
    let mut to_parse = buf.clone();
    buf.clear();
    to_parse.pop();
    let parsed_string = String::from_utf8(to_parse)
        .expect("Couldn't parse to a String");
    let parsed_value = parsed_string.parse::<u64>();

    match parsed_value {
        Err(e) => {
            println!("Couldn't parse {} to an integer : {}", parsed_string, e);
            (0, 0)
        }
        Ok(v) => (v, (num_bytes - 1) as u32)
    }
}

fn get_first_digits(val: u64, len: u32, n: u32) -> u64 {
    val / 10_u64.pow(len - n)
}

fn make_invalid_code(digits: u64, len: u32, n: u32) -> u64 {
    if n < 2 { return 0; }
    let mut val = digits;
    let power = 10_u64.pow(len);

    for _ in 1..n {
        val *= power;
        val += digits;
    }

    val
}

fn find_invalid_codes_of_len(val1: u64, val2: u64, len: u32, pattern_length: u32) -> u64 {
    if len % pattern_length != 0 { return 0; }

    let mut sum_invalid = 0;
    let mut test_digits = get_first_digits(val1, len, pattern_length);
    let mut test_val = make_invalid_code(test_digits, pattern_length, len / pattern_length);

    while test_val <= val2 && test_val > 0 {
        if test_val >= val1 {
            println!("  {}", test_val);
            sum_invalid += test_val;
        }
        test_digits += 1;
        test_val = make_invalid_code(test_digits, pattern_length, len / pattern_length);
    }

    sum_invalid
}

fn check_all(val1: u64, val2: u64, length: u32) -> u64 {
    println!("{} - {}", val1, val2);
    match length {
        1 => 0,
        4 => find_invalid_codes_of_len(val1, val2, length, 2),
        6 => find_invalid_codes_of_len(val1, val2, length, 2)
                + find_invalid_codes_of_len(val1, val2, length, 3)
                - find_invalid_codes_of_len(val1, val2, length, 1),
        8 => find_invalid_codes_of_len(val1, val2, length, 4),
        9 => find_invalid_codes_of_len(val1, val2, length, 3),
        10 => find_invalid_codes_of_len(val1, val2, length, 2)
                + find_invalid_codes_of_len(val1, val2, length, 5)
                - find_invalid_codes_of_len(val1, val2, length, 1),
        _ => find_invalid_codes_of_len(val1, val2, length, 1),
    }
}

fn main() {
    let path = Path::new("src/day2.data");
    let file = File::open(&path).expect("Couldn't open file");
    let mut reader = io::BufReader::new(file);
    let mut buf = vec![];

    let mut sum_invalid_1: u64 = 0;
    let mut sum_invalid_2: u64 = 0;
    loop {
        let (val1, len1) = parse_until_delimiter_u64(&mut reader, &mut buf, b'-');
        let (val2, len2) = parse_until_delimiter_u64(&mut reader, &mut buf, b',');
        if len1 == 0 && len2 == 0 { break; }
        
        if len1 == len2 {
            if len1 % 2 == 0 { sum_invalid_1 += find_invalid_codes_of_len(val1, val2, len1, len1/2); }

            sum_invalid_2 += check_all(val1, val2, len1);
        } else {
            if len1 % 2 == 0 { sum_invalid_1 += find_invalid_codes_of_len(val1, 10_u64.pow(len1)-1, len1, len1/2); }
            else { sum_invalid_1 += find_invalid_codes_of_len(10_u64.pow(len1), val2, len2, len2/2); }

            sum_invalid_2 += check_all(val1, 10_u64.pow(len1)-1, len1);
            sum_invalid_2 += check_all(10_u64.pow(len1), val2, len2);
        }
    }
    println!("Sum of invalid codes : {} (part 1)", sum_invalid_1);
    println!("Sum of invalid codes : {} (part 2)", sum_invalid_2);
}