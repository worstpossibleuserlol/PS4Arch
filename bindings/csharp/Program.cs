using System.Runtime.InteropServices;
using System.Text;

namespace PS4Arch.Binding;

public enum CompatibilityStatus
{
    Confirmed = 0,
    Partial = 1,
    Untested = 2,
    Unknown = 3,
    Incompatible = 4
}

public sealed record CompatibilityResult(
    CompatibilityStatus Status,
    bool SafeToLaunch,
    string Headline);

internal static unsafe class NativeMethods
{
    [StructLayout(LayoutKind.Sequential)]
    internal struct NativeCompatibilityResult
    {
        public int Status;
        public int SafeToLaunch;
        public fixed byte Headline[384];
    }

    [DllImport(
        "ps4arch_sdk",
        EntryPoint = "ps4arch_query_compatibility",
        CallingConvention = CallingConvention.Cdecl)]
    internal static extern int QueryCompatibility(
        [MarshalAs(UnmanagedType.LPUTF8Str)] string model,
        [MarshalAs(UnmanagedType.LPUTF8Str)] string firmware,
        [MarshalAs(UnmanagedType.LPUTF8Str)] string southbridge,
        out NativeCompatibilityResult result);
}

public static unsafe class PS4Arch
{
    public static CompatibilityResult QueryCompatibility(
        string model,
        string firmware,
        string southbridge)
    {
        ArgumentNullException.ThrowIfNull(model);
        ArgumentNullException.ThrowIfNull(firmware);
        ArgumentNullException.ThrowIfNull(southbridge);

        int code = NativeMethods.QueryCompatibility(
            model, firmware, southbridge, out var native);

        if (code != 0)
        {
            throw new InvalidOperationException(
                $"PS4Arch SDK query failed with error code {code}");
        }

        if (!Enum.IsDefined(typeof(CompatibilityStatus), native.Status))
        {
            throw new InvalidOperationException(
                $"PS4Arch SDK returned unknown status {native.Status}");
        }

        string headline;
        // The native result is a local unmanaged struct, so its fixed buffer
        // is already pinned for the lifetime of this stack-local value.
        byte* buffer = native.Headline;
        int length = 0;
        while (length < 384 && buffer[length] != 0)
        {
            length++;
        }

        headline = Encoding.UTF8.GetString(new ReadOnlySpan<byte>(buffer, length));

        return new CompatibilityResult(
            (CompatibilityStatus)native.Status,
            native.SafeToLaunch != 0,
            headline);
    }
}

internal static class Program
{
    private static int Main()
    {
        try
        {
            var result = PS4Arch.QueryCompatibility("CUH-1000A", "14.00", "aeolia");
            if (result.Status != CompatibilityStatus.Untested)
            {
                throw new Exception($"Expected Untested, received {result.Status}");
            }

            if (result.SafeToLaunch)
            {
                throw new Exception("An untested profile must never be launchable");
            }

            if (string.IsNullOrWhiteSpace(result.Headline))
            {
                throw new Exception("Expected a native compatibility headline");
            }

            Console.WriteLine("All PS4Arch C# binding tests passed.");
            return 0;
        }
        catch (Exception error)
        {
            Console.Error.WriteLine(error);
            return 1;
        }
    }
}
