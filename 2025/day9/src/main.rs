use std::path::Path;
use std::fs::File;
use std::io::{self, BufRead};

#[derive(Copy, Clone)]
enum Color { Red, Green, X, White, WX, }
#[derive(Clone)]
struct Tile (Color, i32, i32);

fn rect_area(rect: &(i32, i32, i32, i32)) -> u64 {
    ((rect.0 - rect.2).abs() as u64 + 1) * ((rect.1 - rect.3).abs() as u64 + 1)
}

fn part1(red_tiles: &Vec<(i32, i32)>) {
    let mut rects: Vec<(i32, i32, i32, i32)> = Vec::new();
    for tile1 in 0..red_tiles.len() {
        for tile2 in tile1+1..red_tiles.len() {
            rects.push((red_tiles[tile1].0, red_tiles[tile1].1, red_tiles[tile2].0, red_tiles[tile2].1))
        }
    }

    let max_rect = rects.iter()
        .max_by_key(|þ| rect_area(þ))
        .expect("Couldn't find max value");
    println!("{:?} {}", max_rect, rect_area(max_rect));
}

fn print_grid(grid: &Vec<Vec<Tile>>) {
    println!("Printing grid: ");
    for line in grid {
        for tile in line {
            match tile.0 {
                Color::Red => print!("#"),
                Color::Green => print!("·"),
                Color::X => print!("X"),
                Color::White => print!(" "),
                Color::WX => print!(" "),
            }
        }
        println!()
    }
}

fn insert_at(line: &mut Vec<Tile>, index: i32, element: Tile) {
    if index >= 0 {
        line.insert(index as usize, element);
    } else {
        line.insert((line.len() as i32 + index + 1) as usize, element);
    }
}

fn insert_line_at(grid: &mut Vec<Vec<Tile>>, index: i32, line: Vec<Tile>) {
    if index >= 0 {
        grid.insert(index as usize, line);
    } else {
        grid.insert((grid.len() as i32 + index + 1) as usize, line);
    }
}

fn part2(red_tiles: &Vec<(i32, i32)>) {
    let mut grid: Vec<Vec<Tile>> = Vec::new(); //grid[y][x]
    grid.push(vec![Tile(Color::Red, red_tiles[0].0, red_tiles[0].1)]);
    let mut prev_pos = (0, 0);
    for i in 1..red_tiles.len() {
        print_grid(&grid);

        let tile = Tile(Color::Red, red_tiles[i].0, red_tiles[i].1);
        let prev_tile = &grid[prev_pos.1][prev_pos.0];
        let first_corner = grid.first().expect("A").first().expect("B");
        let last_corner = grid.last().expect("A").last().expect("B");

        if tile.1 == prev_tile.1 { //cas x égal
            let new_pos;
            let index; 
            if tile.2 < first_corner.2 { //cas y oob<
                new_pos = (prev_pos.0, 0);
                index = 0;
            } else if tile.2 > last_corner.2 { //cas y oob> 
                new_pos = (prev_pos.0, grid.len()+1);
                index = -1;
            } else { break; }

            let mut green_line: Vec<Tile> = vec![Tile(Color::White, 0, 0); grid[0].len()];
            let mut red_line: Vec<Tile> = (0..grid[0].len())
                .map(|i| { if i % 2 == 0 { Tile(Color::WX, i as i32, tile.2) } 
                                  else { Tile(Color::White, 0, 0) } }).collect();
            green_line[new_pos.0] = Tile(Color::Green, 0, 0);
            red_line[new_pos.0] = tile;
            insert_line_at(&mut grid, index, green_line);
            insert_line_at(&mut grid, index, red_line);

            prev_pos = new_pos
        } else if tile.2 == prev_tile.2 { //cas y égal            
            let new_pos;
            let index; 
            if tile.1 < first_corner.1 { //cas x oob<
                new_pos = (0, prev_pos.1);
                index = 0;
            } else if tile.1 > last_corner.1 { //cas x oob> 
                new_pos = (grid[0].len()+1, prev_pos.1);
                index = -1;
            } else { break; }

            for line in 0..grid.len() {
                if line == new_pos.1 {
                    insert_at(&mut grid[line], index, Tile(Color::Green, 0, 0));
                    insert_at(&mut grid[line], index, tile.clone());
                } else {
                    insert_at(&mut grid[line], index, Tile(Color::White, 0, 0));
                    if line % 2 == 0 {
                        insert_at(&mut grid[line], index, Tile(Color::White, 0, 0));
                    } else {
                        let first_col_1 = grid[line][0].1;
                        insert_at(&mut grid[line], index, Tile(Color::WX, first_col_1, tile.2));
                    }
                }
            }

            prev_pos = new_pos
        } else {
            println!("Problem encountered");
            break;
        }
    }
}

fn main() {
    let path = Path::new("src/day9.data");
    let file = File::open(path).expect("Couldn't open file");
    let reader = io::BufReader::new(file);

    let mut red_tiles: Vec<(i32, i32)> = Vec::new();
    for line in reader.lines() {
        let line = line.expect("Couldn't read line");
        let vals: Vec<&str> = line.split(',').collect();
        red_tiles.push((
            vals[0].parse().expect("Couldn't parse value"), 
            vals[1].parse().expect("Couldn't parse value")
        ));
    }

    part2(&red_tiles);
}
