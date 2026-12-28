use std::fs::*;
fn main() {
    let model = read("model.bin").unwrap();
    let mut out = Vec::new();
    for image in read("images.bin").unwrap().chunks_exact(784) {
        let mut a = image.to_vec();
        let mut base = 0;
        for (n, shift) in [(128, 10), (64, 8), (10, 0)] {
            let mut b = vec![];
            for y in 0..n {
                let row = base + 4 * (y / 4) * (4 + a.len());
                let bias = row + 4 * (y % 4);
                let mut acc = i32::from_le_bytes(model[bias..bias + 4].try_into().unwrap());
                for (j, &x) in a.iter().enumerate() {
                    acc += x as i32 * model[row + 16 + 4 * j + y % 4] as i8 as i32;
                }
                if shift == 0 {
                    out.extend(acc.to_le_bytes());
                } else {
                    b.push(((acc.max(0) + (1 << (shift - 1))) >> shift).min(255) as u8);
                }
            }
            base += 4 * ((n + 3) / 4) * (4 + a.len());
            a = b;
        }
        assert_eq!(base, model.len());
    }
    write("rust.bin", out).unwrap();
}
