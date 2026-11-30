import Lean

/- The basis map used by the finite catalogue certificates. Starting at the
   origin, XOR each direction whose coordinate bit is set. -/
namespace Sidon11.Geometry

private theorem interchange (a b c d : Nat) :
    (a ^^^ b) ^^^ (c ^^^ d) = (a ^^^ c) ^^^ (b ^^^ d) := by
  apply Nat.eq_of_testBit_eq
  intro j
  simp only [Nat.testBit_xor]
  cases a.testBit j <;> cases b.testBit j <;> cases c.testBit j <;>
    cases d.testBit j <;> decide

private theorem xor_shift (a b : Nat) :
    (a ^^^ b) >>> 1 = (a >>> 1) ^^^ (b >>> 1) := by
  apply Nat.eq_of_testBit_eq
  intro j
  simp

private theorem switchBits (u v : Bool) (x : Nat) :
    (if u.xor v then x else 0) = (if u then x else 0) ^^^ (if v then x else 0) := by
  apply Nat.eq_of_testBit_eq
  intro j
  cases u <;> cases v <;> simp [Bool.xor, Nat.testBit_xor] <;> cases x.testBit j <;> rfl

def linear : List Nat → Nat → Nat
  | [], _ => 0
  | b :: bs, x => (if x.testBit 0 then b else 0) ^^^ linear bs (x >>> 1)

theorem linear_xor (bs : List Nat) (x y : Nat) :
    linear bs (x ^^^ y) = linear bs x ^^^ linear bs y := by
  induction bs generalizing x y with
  | nil => rfl
  | cons b bs ih =>
    simp only [linear, Nat.testBit_xor, xor_shift, ih, switchBits]
    exact interchange _ _ _ _

def affine (origin : Nat) (bs : List Nat) (x : Nat) := origin ^^^ linear bs x

theorem affine_pair_sum (o : Nat) (bs : List Nat) (x y : Nat) :
    affine o bs x ^^^ affine o bs y = linear bs (x ^^^ y) := by
  rw [linear_xor]
  unfold affine
  apply Nat.eq_of_testBit_eq
  intro j
  simp only [Nat.testBit_xor]
  cases o.testBit j <;> cases (linear bs x).testBit j <;>
    cases (linear bs y).testBit j <;> rfl

/-- For a nonsingular frame, pair collisions hold in one coordinate system
    exactly when they hold in the other. The finite checker tests bijectivity
    of each supplied frame explicitly. -/
theorem frame_preserves_collisions {bs : List Nat} {bound : Nat}
    (injective : ∀ x y, x < 2^bound → y < 2^bound → linear bs x = linear bs y → x=y)
    (origin : Nat) (a b c d : Fin (2^bound)) :
    affine origin bs a.val ^^^ affine origin bs b.val =
    affine origin bs c.val ^^^ affine origin bs d.val ↔
    a.val ^^^ b.val = c.val ^^^ d.val := by
  rw [affine_pair_sum, affine_pair_sum]
  exact ⟨injective _ _ (Nat.xor_lt_two_pow a.isLt b.isLt)
    (Nat.xor_lt_two_pow c.isLt d.isLt), congrArg (linear bs)⟩

/-- The 11-bit storage layout used by the four-layer search. -/
def pack (tag : Fin 4) (low : Fin 512) := 512*tag.val + low.val

private theorem test_packed (tag : Fin 4) (low : Fin 512) (j : Nat) :
    (pack tag low).testBit j =
    (if j < 9 then low.val.testBit j else tag.val.testBit (j-9)) := by
  exact Nat.testBit_mul_pow_two_add tag.val (i:=9) low.isLt j

theorem packed_collision (a b c d : Fin 4) (w x y z : Fin 512) :
    pack a w ^^^ pack b x = pack c y ^^^ pack d z ↔
    (a.val ^^^ b.val = c.val ^^^ d.val ∧ w.val ^^^ x.val = y.val ^^^ z.val) := by
  constructor
  · intro e
    constructor
    · apply Nat.eq_of_testBit_eq
      intro j
      have h := congrArg (fun t : Nat => t.testBit (9+j)) e
      simp only [Nat.testBit_xor, test_packed] at h ⊢
      simpa [show ¬ 9+j < 9 by omega, show 9+j-9 = j by omega] using h
    · apply Nat.eq_of_testBit_eq
      intro j
      by_cases small : j < 9
      · have h := congrArg (fun t : Nat => t.testBit j) e
        simpa [test_packed, small] using h
      · have large : 9 ≤ j := by omega
        have upper : 512 ≤ 2^j := Nat.pow_le_pow_of_le_right (n:=2) (by decide) large
        have zero (v : Fin 512) := Nat.testBit_lt_two_pow (Nat.lt_of_lt_of_le v.isLt upper)
        simp [zero]
  · rintro ⟨top,low⟩
    apply Nat.eq_of_testBit_eq
    intro j
    by_cases small : j < 9
    · have h := congrArg (fun t : Nat => t.testBit j) low
      simpa [test_packed, small] using h
    · have h := congrArg (fun t : Nat => t.testBit (j-9)) top
      simpa [test_packed, small] using h

#print axioms frame_preserves_collisions
#print axioms packed_collision
end Sidon11.Geometry
