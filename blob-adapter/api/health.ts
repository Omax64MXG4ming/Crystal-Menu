export async function GET(): Promise<Response> {
    return Response.json({
        name: "Neo Blob Adapter",
        status: "running",
        version: "1.0.0"
    });
}
