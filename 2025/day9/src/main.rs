use std::path::Path;
use std::fs::File;
use std::io::{self, BufRead};

#[derive(Copy, Clone, PartialEq)]
enum Color { Red, Green, X, White, WX, Yellow, }
#[derive(Clone)]
struct Tile (Color, i32, i32);

fn rect_area(rect: &(i32, i32, i32, i32)) -> u64 {
    ((rect.0 - rect.2).abs() as u64 + 1) * ((rect.1 - rect.3).abs() as u64 + 1)
}

fn _part1(red_tiles: &Vec<(i32, i32)>) {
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

fn _print_grid(grid: &Vec<Vec<Tile>>) {
    println!("Printing grid: ");
    for line in grid {
        for tile in line {
            match tile.0 {
                Color::Red => print!("#"),
                Color::Green => print!("+"),
                Color::X => print!("X"),
                Color::White => print!(" "),
                Color::WX => print!("·"),
                Color::Yellow => print!("¤")
            }
        }
        println!()
    }
}

fn get_grid(red_tiles: &Vec<(i32, i32)>) -> Vec<Vec<Tile>> {
    let mut grid: Vec<Vec<Tile>> = Vec::new(); //grid[y][x]
    grid.push(vec![Tile(Color::Red, red_tiles[0].0, red_tiles[0].1)]);
    let mut prev_pos = (0, 0);
    for i in 1..red_tiles.len() {
        prev_pos = unnested_loop(&mut grid, prev_pos, Tile(Color::Red, red_tiles[i].0, red_tiles[i].1));
    }
    unnested_loop(&mut grid, prev_pos, Tile(Color::Red, red_tiles[0].0, red_tiles[0].1));
    grid
}

fn unnested_loop(grid: &mut Vec<Vec<Tile>>, prev_pos: (usize, usize), tile: Tile) -> (usize, usize) {
    let prev_tile = &grid[prev_pos.1][prev_pos.0];
    let first_corner = &grid[0][0];
    let last_corner = grid.last().expect("Last not found").last().expect("Last not found");

    let new_pos;
    let mut oob = true;
    let mut add = true;
    if tile.1 == prev_tile.1 { //cas x égal
        if tile.2 < first_corner.2 { //cas y oob<
            new_pos = (prev_pos.0, 0);
        } else if tile.2 > last_corner.2 { //cas y oob> 
            new_pos = (prev_pos.0, grid.len()+1);
        } else { //cas ib
            let mut val_found = grid.len()+1;
            for line in (0..grid.len()).step_by(2) {
                let curr_val = grid[line][0].2;
                if curr_val >= tile.2 {
                    add = curr_val != tile.2;
                    val_found = line as usize;
                    break;
                }
            }
            new_pos = (prev_pos.0, val_found);
            oob = false;
        }

        if add {
            let green_line: Vec<Tile>;
            let mut red_line: Vec<Tile>;

            if oob {
                green_line = vec![Tile(Color::White, 0, 0); grid[0].len()];
                red_line = (0..grid[0].len())
                    .map(|i| { if i % 2 == 0 { Tile(Color::WX, grid[0][i].1, tile.2) } 
                                else { Tile(Color::White, 0, 0) } }).collect();
            } else {
                green_line = grid[new_pos.1-1].clone();
                red_line = grid[new_pos.1-1].clone();
                for i in (0..red_line.len()).step_by(2) {
                    red_line[i] = Tile(match red_line[i].0 {
                        Color::White => Color::WX,
                        Color::Green => Color::X,
                        _ => panic!("That shouldn't be there")
                    }, grid[0][i].1, tile.2);
                }
            }

            grid.insert(new_pos.1.min(grid.len()), green_line);
            grid.insert(new_pos.1.min(grid.len()), red_line);
        }
        grid[new_pos.1][new_pos.0] = tile;
        fill_green_1(grid, new_pos, prev_pos, add);
    } else if tile.2 == prev_tile.2 { //cas y égal            
        if tile.1 < first_corner.1 { //cas x oob<
            new_pos = (0, prev_pos.1);
        } else if tile.1 > last_corner.1 { //cas x oob> 
            new_pos = (grid[0].len()+1, prev_pos.1);
        } else {
            let mut val_found = grid.len()+1;
            for col in (0..grid[0].len()).step_by(2) {
                let curr_val = grid[0][col].1;
                if curr_val >= tile.1 {
                    add = curr_val != tile.1;
                    val_found = col as usize;
                    break;
                }
            }
            new_pos = (val_found, prev_pos.1);
            oob = false;
        }

        if add {
            for line in 0..grid.len() {
                let len = grid[line].len();
                let line_y = grid[line][0].2;
                if oob {
                    grid[line].insert(new_pos.0.min(len), Tile(Color::White, 0, 0));
                    if line % 2 != 0 {
                        grid[line].insert(new_pos.0.min(len+1), Tile(Color::White, 0, 0));
                    } else {
                        grid[line].insert(new_pos.0.min(len+1), Tile(Color::WX, tile.1, line_y));
                    }
                } else {
                    let color = grid[line][new_pos.0-1].0;
                    grid[line].insert(new_pos.0, Tile(color, 0, 0));
                    if line % 2 != 0 {
                        grid[line].insert(new_pos.0, Tile(color, 0, 0));
                    } else {
                        grid[line].insert(new_pos.0, Tile(match color {
                            Color::Green => Color::X,
                            Color::White => Color::WX,
                            _ => panic!("That shouldn't be there"),
                        }, tile.1, line_y));
                    }
                }
            }
        }
        grid[new_pos.1][new_pos.0] = tile;
        fill_green_0(grid, new_pos, prev_pos, add);        
    } else {
        println!("Problem encountered");
        return (0, 0);
    }
    new_pos
}

fn fill_green_0(grid: &mut Vec<Vec<Tile>>, new_pos: (usize, usize), prev_pos: (usize, usize), add: bool) {
    if new_pos.0 > prev_pos.0 {
        for col in prev_pos.0+1..new_pos.0 {
            grid[new_pos.1][col].0 = if col % 2 == 0 { Color::X } else { Color::Green };
        }
    } else {
        for col in new_pos.0+1..prev_pos.0 + (2*add as usize) {
            grid[new_pos.1][col].0 = if col % 2 == 0 { Color::X } else { Color::Green };
        }
    }
}
fn fill_green_1(grid: &mut Vec<Vec<Tile>>, new_pos: (usize, usize), prev_pos: (usize, usize), add: bool) {
    if new_pos.1 > prev_pos.1 {
        for line in prev_pos.1+1..new_pos.1 {
            grid[line][new_pos.0].0 = if line % 2 == 0 { Color::X } else { Color::Green };
        }
    } else {
        for line in new_pos.1+1..prev_pos.1 + (2*add as usize) {
            grid[line][new_pos.0].0 = if line % 2 == 0 { Color::X } else { Color::Green };
        }
    }
}

fn repaint_grid(grid: &mut Vec<Vec<Tile>>) {
    for line in grid[1..].iter_mut().step_by(2) {
        let mut is_in = false;
        for tile in (1..line.len()).step_by(2) {
            if line[tile].0 != Color::White { panic!("You failed"); }
            if line[tile-1].0 == Color::Green { is_in = !is_in; }
            if is_in { line[tile].0 = Color::Yellow; }
        }
    }
}

fn get_rects(grid: &Vec<Vec<Tile>>) -> Vec<(i32, i32, i32, i32)> {
    let mut rects: Vec<(i32, i32, i32, i32)> = Vec::new();
    for s_line in (1..grid.len()).step_by(2) {
        for s_col in (1..grid[s_line].len()).step_by(2) {
            if grid[s_line][s_col].0 != Color::Yellow { continue; }
            let mut e_line = s_line;
            let mut max_col = grid[e_line].len()-2;
            while e_line < grid.len() && grid[e_line][s_col].0 == Color::Yellow {
                let mut e_col = s_col;
                while e_col <= max_col && grid[e_line][e_col].0 == Color::Yellow {

                    if (grid[s_line-1][s_col-1].0 == Color::Red && grid[e_line+1][e_col+1].0 == Color::Red) ||
                        (grid[s_line-1][e_col+1].0 == Color::Red && grid[e_line+1][s_col-1].0 == Color::Red) {
                            rects.push((grid[s_line-1][s_col-1].1, grid[s_line-1][s_col-1].2, grid[e_line+1][e_col+1].1, grid[e_line+1][e_col+1].2))
                        }

                    e_col += 2;
                }
                max_col = e_col - 2;
                e_line += 2;
            }
        }
    }
    rects
}

fn part2(red_tiles: &Vec<(i32, i32)>) {
    let mut grid = get_grid(red_tiles);
    repaint_grid(&mut grid);
    let rects = get_rects(&grid);
    let max_rect = rects.iter()
        .max_by_key(|ł| rect_area(ł))
        .expect("Couldn't find max rect");
    println!("{:?} of area {}", max_rect, rect_area(max_rect));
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