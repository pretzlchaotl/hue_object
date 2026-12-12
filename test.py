
from huecore import hue
from operator import itemgetter


p = hue(0.0)
q = hue(5.0)
print(f"\n{p = !s}\n{q = !s}\n{p * q = !s}\n{repr(q) = !s}")


print("╔════════╦════════╦════════╦════════╗")
print("╠════════╩════════╬════════╩════════╣")

qw = 7

for i in range(13):
    p = (i * 0.5) if i else float("nan")
    p = hue(p)
    hlog_ᴘ = p.reverse_huelog
    print(
    f"╠════════╦════════╩════════╦════════╣\n"\
    f"╠════════╣⠀⠀⠀⠀⠀⠀({p = !s})⠀⠀⠀⠀⠀╠════════╣\n"\
    f"╠════════╩════════╦════════╩════════╣")
    for j in range(0, 12):
        n = j * 0.125
        qn = p ** n
        m = hlog_ᴘ(qn)
        qm = p ** m
        qnst, qmst = map(str, (qn, qm))
        qnst = qnst.rjust(qw)
        qmst = qnst.rjust(qw)
        print(
        f"║⠀{p}**{n:+} ==> {qnst}⠀║⠀{qnst}.log(p)=>{m}⠀║\n"\
        f"║⠀{p}**{m:+} ==> {qmst}⠀║⠀⠀⠀⠀⠀⠀⠀⠀{'ꔷꕺ'[m==n]}⠀⠀⠀⠀⠀⠀⠀⠀║")
        assert (qm == qn)

print("╠════════╦════════╬════════╦════════╣")
print("╚════════╩════════╩════════╩════════╝")


